set(CMAKE_SYSTEM_NAME Generic) # Bare metal no OS
set(CMAKE_SYSTEM_PROCESSOR arm) # CPU target Architecture
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY) # Stops compiler test from attempting to link host .exe
set(CMAKE_C_COMPILER arm-none-eabi-gcc) # sets the C compiler
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc) # Uses GCC as the assembler frontend for .s startup files
set(CMAKE_OBJCOPY arm-none-eabi-objcopy) # Tool to convert .elf to .bin and .hex
set(CMAKE_SIZE arm-none-eabi-size) # Tool that prints Flash/RAM usage
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER) # Run host build tools from windows
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY) # Prevent accidental link windows .lib/.a files
set(CMAKE_FIND_ROOT_PATH__MODE_INCLUDE ONLY) # Prevent accidental include windows host headers