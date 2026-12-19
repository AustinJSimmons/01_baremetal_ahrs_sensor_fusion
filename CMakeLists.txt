cmake_minimum_required(VERSION 3.22)
project(ahrs_firmware LANGUAGES C ASM) # ASM required for startup_stm32f446retx.s

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON) # Keep GNU ext used in CMSIS cmsis_gcc.h
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Emits build/compile_commands.json for vscode

set(CPU_FLAGS
    -mcpu=cortex-m4
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -mthumb
)

add_executable(ahrs.elf 
    app/main.c
    core/startup/startup_stm32f446retx.s
    core/cmsis/Device/ST/STM32F4xx/Source/system_stm32f4xx.c
    core/clock.c
)

target_compile_options(ahrs.elf PRIVATE ${CPU_FLAGS} -Wall -Wextra -Werror -ffunction-sections -fdata-sections -g3 -O0) # Tells GCC to FPU instructions and pass float args in Cortex-M4 FPU regs (s0-s15)
target_link_options(ahrs.elf PRIVATE 
    ${CPU_FLAGS} 
    -T${CMAKE_SOURCE_DIR}/core/linker/STM32F446RETx_FLASH.ld # STM32F446RE Flash 512KB and SRAM 128KB mem layout
    -Wl,-Map=${CMAKE_BINARY_DIR}/ahrs.map # emits .map
    -Wl,--gc-sections # gb collects from flash
    --specs=nano.specs # link compact newlib-nano C lib
    --specs=nosys.specs # bare-metal stubs for POSIX sytscalls
    -Wl,--no-warn-rwx-segments # Silence GCC 14 binutils RWX seg warning
) # Tells arm-none-eabi-gcc which variant of libc/libm/libgcc to pick

target_include_directories(ahrs.elf PRIVATE
    core
    core/cmsis/Include
    core/cmsis/Device/ST/STM32F4xx/Include
)

target_compile_definitions(ahrs.elf PRIVATE
    STM32F446xx
    HSE_VALUE=8000000UL # override 25 MHz default to 8MHz
)

set_target_properties(ahrs.elf PROPERTIES LINK_DEPENDS ${CMAKE_SOURCE_DIR}/core/linker/STM32F446RETx_FLASH.ld) # auto relink whenever linker script edited

add_custom_command(TARGET ahrs.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:ahrs.elf> ${CMAKE_BINARY_DIR}/ahrs.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:ahrs.elf> ${CMAKE_BINARY_DIR}/ahrs.hex
    COMMAND ${CMAKE_SIZE} --format=berkeley $<TARGET_FILE:ahrs.elf>
    COMMENT "Generating .bin/.hex and printing Flash/RAM usage"
)