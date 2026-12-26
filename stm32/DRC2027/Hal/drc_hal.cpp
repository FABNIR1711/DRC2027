#include "drc_hal.h"
#include "controller.hpp"
#include "drive.hpp"
#ifdef DRC_FDCAN
#include "c620_hal.hpp"
#endif
#include <new>
namespace {
using namespace drc;
struct Critical {
  uint32_t mask = __get_PRIMASK();
  Critical() { __disable_irq(); }
  ~Critical() { __set_PRIMASK(mask); }
};
alignas(4) Byte rx[512];
alignas(4) Wire tx;
alignas(Controller) Byte storage[sizeof(Controller)];
Controller *controller{};
UART_HandleTypeDef *uart{};
Parser parser;
Scheduler schedule;
Inputs inputs;
Measurements measurements;
Inhibited hardware;
Geometry geometry;
volatile bool error{}, busy{}, event{};
volatile uint64_t ticks{};
uint64_t last_poll{}, tx_at{};
unsigned tail{};
uint64_t now() {
  Critical guard;
  return ticks;
}
void fail() {
  Critical guard;
  error = true;
  inputs.uart_fault = true;
  controller->tick(ticks, inputs);
  parser.reset(true);
}
} // namespace
int drc_start(UART_HandleTypeDef *u, uint32_t boot) {
  if (controller || !u || !u->hdmarx || !u->hdmatx || u->hdmarx->Mode != DMA_LINKEDLIST_CIRCULAR)
    return 0;
  u->Init.BaudRate = 230400;
  u->Init.WordLength = UART_WORDLENGTH_8B;
  u->Init.StopBits = UART_STOPBITS_1;
  u->Init.Parity = UART_PARITY_NONE;
  u->Init.Mode = UART_MODE_TX_RX;
  u->Init.HwFlowCtl = UART_HWCONTROL_NONE;
  if (HAL_UART_Init(u) != HAL_OK)
    return 0;
  uart = u;
  {
    Critical guard;
    last_poll = ticks;
    Profile limits{};
#ifdef DRC_FDCAN
    limits = can_profile();
#endif
    controller = new (storage) Controller(boot, limits);
  }
  if (HAL_UARTEx_ReceiveToIdle_DMA(u, rx, sizeof rx) != HAL_OK) {
    fail();
    return 0;
  }
  return 1;
}
void drc_rx_event(UART_HandleTypeDef *u, uint16_t position) {
  if (u == uart) {
    if (position > sizeof rx)
      error = true;
    event = true;
  }
}
void drc_uart_error(UART_HandleTypeDef *u) {
  if (u == uart)
    error = true;
}
void drc_tx_done(UART_HandleTypeDef *u) {
  if (u == uart)
    busy = false;
}
void drc_safety_1ms(int estop) {
  Critical guard;
  ++ticks;
  if (!controller)
    return;
  inputs.estop = estop;
  inputs.uart_fault = error;
#ifdef DRC_FDCAN
  if (can_bound()) {
    can_tick(ticks, *controller, inputs, measurements);
    return;
  }
#endif
  controller->tick(ticks, inputs);
  output(*controller, geometry, hardware);
}
void drc_poll() {
  if (!controller)
    return;
  uint64_t t = now();
  // At 230400 8N1 a complete wrap takes 22.2 ms. Fail before wrap ambiguity.
  if (t - last_poll >= 10 || error || (busy && t - tx_at >= 15)) {
    fail();
    return;
  }
  if (event || t != last_poll) {
    event = false;
    last_poll = t;
    unsigned remaining = __HAL_DMA_GET_COUNTER(uart->hdmarx);
    if (remaining > sizeof rx) {
      fail();
      return;
    }
    unsigned head = (sizeof rx - remaining) % sizeof rx;
    __DMB();
    while (tail != head) {
      unsigned n = (head > tail ? head : sizeof rx) - tail;
      parser.feed(rx + tail, n, t, true, [](Reject r, const Frame &f) {
        Critical guard;
        if (!error)
          controller->accept(ticks, r, f);
      });
      tail = (tail + n) % sizeof rx;
    }
    if (parser.expire(t)) {
      Critical guard;
      controller->accept(ticks, Format, {});
    }
  }
  if (busy)
    return;
  Frame f;
  {
    Critical guard;
    auto type = schedule.next(ticks, *controller);
    if (!type)
      return;
    f = controller->prepare(type, ticks, measurements);
  }
  tx = encode(f);
  {
    Critical guard;
    if (error || controller->session() != f.session)
      return;
    busy = true;
    tx_at = ticks;
    if (HAL_UART_Transmit_DMA(uart, tx.data, tx.size) != HAL_OK) {
      busy = false;
      error = true;
      return;
    }
    controller->sent(f, tx_at);
    schedule.sent(f.type, tx_at);
  }
}

#ifdef DRC_FDCAN
extern "C" void drc_can_rx(FDCAN_HandleTypeDef *h, uint32_t flags) { drc::can_rx_irq(h, flags); }
extern "C" void drc_can_fault(FDCAN_HandleTypeDef *h) { drc::can_error_irq(h); }
#endif
