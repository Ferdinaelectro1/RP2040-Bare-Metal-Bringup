cmake_minimum_required(VERSION 3.12)
project(rp2040_baremetal C ASM)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)

add_compile_options(
    "-mcpu=cortex-m0plus"
    "-mthumb"
    "-O1"
    "-Wall"
)

add_link_options(
    "-mcpu=cortex-m0plus"
    "-mthumb"
    "-T${CMAKE_SOURCE_DIR}/rp2040.ld"
    "--specs=nosys.specs"   # ← pas de syscalls Linux
    "-nostartfiles"         # ← pas de startup GCC
)

set(SOURCES
    boot2.S
    startup.c
    main.c
)

add_executable(${PROJECT_NAME}.elf ${SOURCES})

# Génération du .bin
add_custom_command(
    OUTPUT ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_OBJCOPY} -O binary
            $<TARGET_FILE:${PROJECT_NAME}.elf>
            ${PROJECT_NAME}.bin
    DEPENDS ${PROJECT_NAME}.elf
    COMMENT "Génération du .bin"
)

# Génération du .uf2
add_custom_command(
    OUTPUT ${PROJECT_NAME}.uf2
    COMMAND python3 ${CMAKE_SOURCE_DIR}/uf2conv.py
            ${PROJECT_NAME}.bin
            --base 0x10000000
            --family 0xe48bff56
            -o ${PROJECT_NAME}.uf2
    DEPENDS ${PROJECT_NAME}.bin
    COMMENT "Génération du .uf2"
)

add_custom_target(uf2 ALL DEPENDS ${PROJECT_NAME}.uf2)