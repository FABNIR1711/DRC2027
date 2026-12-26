#pragma once
#include "c620.hpp"
#include "stm32h5xx_hal.h"
namespace drc {
struct CanBoard {
  FDCAN_HandleTypeDef *handle{};
  // Actual nominal timing input after shared kernel clock divider.
  uint32_t clock_hz{};
  C620Config motors{};
  Profile limits{};
  bool enable_tx{};
  bool (*permit)(){};  // read physical permit, ISR-safe
  void (*inhibit)(){}; // independent board shutdown request
};
// Call once before drc_start, after CubeMX initialization.
bool bind_c620(const CanBoard &);
void can_rx_irq(FDCAN_HandleTypeDef *, uint32_t flags);
void can_error_irq(FDCAN_HandleTypeDef *);
Profile can_profile();
bool can_bound();
void can_tick(uint64_t, Controller &, Inputs &, Measurements &);
} // namespace drc
