// Standalone link target. CubeMX projects supply their own main and callbacks.
#include "drc_hal.h"
// With -nostartfiles the CMSIS reset handler uses newlib init arrays.
void _init(void) {}
// Board integration must configure peripherals and reserve a unique boot epoch.
// No default peripheral, pin or output is selected.
__attribute__((weak)) UART_HandleTypeDef *board_uart(uint32_t *generation) {
  *generation = 0;
  return NULL;
}
__attribute__((weak)) int board_estop(void) { return 1; }
void SysTick_Handler(void) {
  HAL_IncTick();
  drc_safety_1ms(board_estop());
}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *u, uint16_t n) { drc_rx_event(u, n); }
void HAL_UART_ErrorCallback(UART_HandleTypeDef *u) { drc_uart_error(u); }
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *u) { drc_tx_done(u); }
int main(void) {
  uint32_t generation = 0;
  if (HAL_Init() == HAL_OK) {
    UART_HandleTypeDef *u = board_uart(&generation);
    if (u && drc_start(u, generation)) {
      for (;;)
        drc_poll();
    }
  }
  for (;;)
    __WFI();
}
#ifdef DRC_FDCAN
void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *h, uint32_t it) { drc_can_rx(h, it); }
void HAL_FDCAN_ErrorCallback(FDCAN_HandleTypeDef *h) { drc_can_fault(h); }
void HAL_FDCAN_ErrorStatusCallback(FDCAN_HandleTypeDef *h, uint32_t it) {
  (void)it;
  drc_can_fault(h);
}
#endif
