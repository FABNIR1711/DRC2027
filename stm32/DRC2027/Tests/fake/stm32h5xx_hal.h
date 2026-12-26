#pragma once
// Host-only HAL seam. The Arm target includes the vendor headers instead.
#include <stdint.h>
#define HAL_OK 0
#define DMA_LINKEDLIST_CIRCULAR 3
#define UART_WORDLENGTH_8B 8
#define UART_STOPBITS_1 1
#define UART_PARITY_NONE 0
#define UART_MODE_TX_RX 3
#define UART_HWCONTROL_NONE 0
struct DMA_HandleTypeDef {
  unsigned Mode, remaining;
};
struct UART_HandleTypeDef {
  DMA_HandleTypeDef *hdmarx, *hdmatx;
  struct {
    unsigned BaudRate, WordLength, StopBits, Parity, Mode, HwFlowCtl;
  } Init;
};
inline unsigned __get_PRIMASK() { return 0; }
inline void __disable_irq() {}
inline void __set_PRIMASK(unsigned) {}
inline void __DMB() {}
inline unsigned __HAL_DMA_GET_COUNTER(DMA_HandleTypeDef *d) {
  return d->remaining;
}
inline int HAL_UART_Init(UART_HandleTypeDef *) { return HAL_OK; }
int HAL_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *, uint8_t *, uint16_t);
int HAL_UART_Transmit_DMA(UART_HandleTypeDef *, uint8_t *, uint16_t);
