#include "drc_hal.h"
#include "protocol.hpp"
#include <cassert>
using namespace drc;
static Byte *ring;
static Frame status;
static unsigned frames[3], head;
static bool pending;
int HAL_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *u, uint8_t *b,
                                 uint16_t n) {
  assert(n == 512);
  ring = b;
  u->hdmarx->remaining = n;
  return HAL_OK;
}
int HAL_UART_Transmit_DMA(UART_HandleTypeDef *, uint8_t *b, uint16_t n) {
  Frame f;
  assert(!pending && b[n - 1] == 0 && decode(b, n - 1, false, f) == Ok);
  frames[f.type - Status]++;
  if (f.type == Status)
    status = f;
  pending = true;
  return HAL_OK;
}
int main() {
  DMA_HandleTypeDef rx{}, tx{};
  UART_HandleTypeDef u{&rx, &tx, {}};
  assert(!drc_start(&u, 1));
  rx.Mode = DMA_LINKEDLIST_CIRCULAR;
  assert(drc_start(&u, 1) && u.Init.BaudRate == 230400);
  auto step = [&](bool estop = false) {
    if (pending) {
      drc_tx_done(&u);
      pending = false;
    }
    drc_safety_1ms(estop);
    drc_poll();
  };
  step();
  assert(status.p[16] == Disarmed && !(status.p[17] & 4));
  auto session = status.session;
  for (int j = 0; j < 60; j++) {
    auto wire = encode({Stop, 1, 0});
    for (size_t i = 0; i < wire.size; i++) {
      ring[head++] = wire.data[i];
      head %= 512;
      rx.remaining = 512 - head;
      if (head == 256 || !head)
        drc_rx_event(&u, head ? head : 512);
    }
    drc_rx_event(&u, head);
    step();
  }
  for (int i = 0; i < 25; i++)
    step();
  assert(status.session == session + 60 && frames[1] && frames[2]);
  step(true);
  for (int i = 0; i < 25; i++)
    step();
  assert(status.p[16] == Estop && (status.p[17] & 2));
  drc_uart_error(&u);
  auto count = frames[0];
  for (int i = 0; i < 40; i++)
    step();
  assert(frames[0] == count);
}
