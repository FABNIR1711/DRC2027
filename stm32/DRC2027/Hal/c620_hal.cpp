#include "c620_hal.hpp"
#include <new>
namespace drc {
namespace {
CanBoard board;
alignas(C620) Byte storage[sizeof(C620)];
C620 *drive{};
volatile bool lost{};
uint32_t pending{};
struct Entry {
  CanData data;
  uint64_t at;
};
Entry rx[16]{};
volatile unsigned head{}, tail{};
uint64_t latest{}, watch_start{};
void cut() {
  lost = true;
  if (board.inhibit)
    board.inhibit();
}
bool send(const CanData &cmd) {
  auto h = board.handle;
  FDCAN_TxHeaderTypeDef tx{};
  tx.Identifier = cmd.id;
  tx.IdType = FDCAN_STANDARD_ID;
  tx.TxFrameType = FDCAN_DATA_FRAME;
  tx.DataLength = FDCAN_DLC_BYTES_8;
  tx.FDFormat = FDCAN_CLASSIC_CAN;
  tx.BitRateSwitch = FDCAN_BRS_OFF;
  tx.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  tx.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
  if (HAL_FDCAN_AddMessageToTxFifoQ(h, &tx, cmd.bytes) != HAL_OK)
    return false;
  pending = HAL_FDCAN_GetLatestTxFifoQRequestBuffer(h);
  return true;
}
} // namespace
bool bind_c620(const CanBoard &b) {
  if (board.handle || !b.handle || !b.motors.mapping_ok() || !b.motors.timeout_ms)
    return false;
  if (b.enable_tx && (!b.permit || !b.inhibit || !b.motors.ready() || !b.limits.configured() ||
                      b.limits.lift || b.limits.arm || b.limits.pump))
    return false;
  auto h = b.handle;
  auto &init = h->Init;
  if (!init.NominalPrescaler || !b.clock_hz ||
      uint64_t(init.NominalPrescaler) * (1ULL + init.NominalTimeSeg1 + init.NominalTimeSeg2) *
              1000000 !=
          b.clock_hz)
    return false;
  init.FrameFormat = FDCAN_FRAME_CLASSIC;
  init.Mode = b.enable_tx ? FDCAN_MODE_NORMAL : FDCAN_MODE_BUS_MONITORING;
  init.AutoRetransmission = DISABLE;
  init.StdFiltersNbr = 1;
  init.ExtFiltersNbr = 0;
  init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
  FDCAN_FilterTypeDef filter{};
  filter.IdType = FDCAN_STANDARD_ID;
  filter.FilterType = FDCAN_FILTER_RANGE;
  filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
  filter.FilterID1 = b.motors.id[0] <= 4 ? 0x201 : 0x205;
  filter.FilterID2 = filter.FilterID1 + 3;
  if (HAL_FDCAN_Init(h) != HAL_OK || HAL_FDCAN_ConfigFilter(h, &filter) != HAL_OK ||
      HAL_FDCAN_ConfigGlobalFilter(h, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT_REMOTE,
                                   FDCAN_REJECT_REMOTE) != HAL_OK)
    return false;
  board = b;
  if (HAL_FDCAN_ActivateNotification(
          h,
          FDCAN_IT_RX_FIFO0_NEW_MESSAGE | FDCAN_IT_RX_FIFO0_MESSAGE_LOST | FDCAN_IT_BUS_OFF |
              FDCAN_IT_ERROR_PASSIVE | FDCAN_IT_ARB_PROTOCOL_ERROR | FDCAN_IT_DATA_PROTOCOL_ERROR,
          0) != HAL_OK ||
      HAL_FDCAN_Start(h) != HAL_OK) {
    cut();
    return false;
  }
  drive = new (storage) C620(b.motors);
  return true;
}
bool can_bound() { return drive != nullptr; }
Profile can_profile() { return drive && board.enable_tx ? board.limits : Profile{}; }
void can_error_irq(FDCAN_HandleTypeDef *h) {
  if (h == board.handle)
    cut();
}
void can_rx_irq(FDCAN_HandleTypeDef *h, uint32_t flags) {
  if (h != board.handle)
    return;
  if (flags & FDCAN_IT_RX_FIFO0_MESSAGE_LOST)
    cut();
  // Serialize with the 1 ms consumer even if the timer has a higher priority.
  unsigned mask = __get_PRIMASK();
  __disable_irq();
  for (unsigned n = 0; n < 3 && HAL_FDCAN_GetRxFifoFillLevel(h, FDCAN_RX_FIFO0); ++n) {
    FDCAN_RxHeaderTypeDef header{};
    Byte payload[64]{};
    if (HAL_FDCAN_GetRxMessage(h, FDCAN_RX_FIFO0, &header, payload) != HAL_OK ||
        header.IdType != FDCAN_STANDARD_ID || header.RxFrameType != FDCAN_DATA_FRAME ||
        header.FDFormat != FDCAN_CLASSIC_CAN || header.DataLength != FDCAN_DLC_BYTES_8 ||
        head - tail >= 16) {
      cut();
      break;
    }
    auto &e = rx[head % 16];
    e.data.id = header.Identifier;
    std::copy_n(payload, 8, e.data.bytes);
    e.at = latest;
    head++;
  }
  __set_PRIMASK(mask);
}
void can_tick(uint64_t now, Controller &c, Inputs &in, Measurements &m) {
  latest = now;
  auto h = board.handle;
  while (tail != head) {
    auto &e = rx[tail % 16];
    if (!drive->receive(e.data, e.at))
      cut();
    tail++;
  }
  FDCAN_ProtocolStatusTypeDef ps{};
  if (HAL_FDCAN_GetProtocolStatus(h, &ps) != HAL_OK || ps.BusOff || ps.ErrorPassive)
    cut();
  if (pending &&
      (HAL_FDCAN_IsTxBufferMessagePending(h, pending) || !(h->Instance->TXBTO & pending))) {
    HAL_FDCAN_AbortTxRequest(h, pending);
    cut();
  }
  pending = 0;
  bool fresh = drive->measure(now, m);
  if (!watch_start)
    watch_start = now;
  if (lost || drive->failed() ||
      (!fresh && (now - watch_start >= board.motors.timeout_ms || c.state() == Active ||
                  c.state() == Armed))) {
    drive->trip();
    cut();
    in.wheel_fault = true;
    m.valid = 0;
  }
  in.permit = board.enable_tx && fresh && !lost && board.permit();
  c.tick(now, in);
  if (!board.enable_tx)
    return;
  if (c.state() == Estop || c.state() == Fault || c.state() == LinkLost)
    board.inhibit();
  auto cmd = drive->step(now, c, in.permit);
  if (drive->failed() || !send(cmd)) {
    cut();
    in.wheel_fault = true;
    in.permit = false;
    c.tick(now, in);
    send(drive->zero());
  }
}
} // namespace drc
