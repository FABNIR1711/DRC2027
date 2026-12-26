#pragma once
#include "stm32h5xx_hal.h"
#ifdef __cplusplus
extern "C" {
#endif
// Pass CubeMX-owned UART after DMA, clocks, GPIO and IRQ setup.
#ifdef DRC_FDCAN
void drc_can_rx(FDCAN_HandleTypeDef *, uint32_t);
void drc_can_fault(FDCAN_HandleTypeDef *);
#endif
int drc_start(UART_HandleTypeDef *uart, uint32_t reserved_boot_generation);
void drc_poll(void);
void drc_safety_1ms(int physical_estop);
void drc_rx_event(UART_HandleTypeDef *uart, uint16_t position);
void drc_uart_error(UART_HandleTypeDef *uart);
void drc_tx_done(UART_HandleTypeDef *uart);
#ifdef __cplusplus
}
#endif
