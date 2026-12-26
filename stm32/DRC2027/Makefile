# External-builder project for STM32CubeIDE. Pass the three SDK paths in the environment.
BUILD ?= build-arm
.PHONY: all
all:
	@test -n "$(DRC_HAL_ROOT)" -a -n "$(DRC_DEVICE_ROOT)" -a -n "$(DRC_CMSIS_CORE)" || (echo "Set DRC_HAL_ROOT, DRC_DEVICE_ROOT and DRC_CMSIS_CORE"; exit 1)
	cmake -S . -B "$(BUILD)" -DCMAKE_TOOLCHAIN_FILE="$(CURDIR)/arm.cmake" -DCMAKE_BUILD_TYPE=Release \
	 -DDRC_HAL_ROOT="$(DRC_HAL_ROOT)" -DDRC_DEVICE_ROOT="$(DRC_DEVICE_ROOT)" -DDRC_CMSIS_CORE="$(DRC_CMSIS_CORE)"
	cmake --build "$(BUILD)"
