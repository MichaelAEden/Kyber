# Copyright 2024-2026 ETH Zurich, University of Bologna and Fondazione Chips-IT.
# Licensed under the Apache License, Version 2.0, see LICENSE for details.
# SPDX-License-Identifier: Apache-2.0
#
# Moritz Scherer <scheremo@iis.ee.ethz.ch>
# Philip Wiese <wiesep@iis.ee.ethz.ch>
# Alberto Dequino <alberto.dequino@unibo.it>

set(TEST_NAME test_kyber)

# Compile Spatz task
add_spatz_task(
    TEST_NAME ${TEST_NAME}
    TASK_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/spatz_task/ntt_task.c
    FIRST_TASK_NAME ntt_task
    INCLUDE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Compile CV32 executable with embedded Spatz binary
add_cv32_executable_with_spatz(
    TARGET_NAME ${TEST_NAME}
    SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/main.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/debug.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/modulo.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ntt.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/polynomial.c
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_modulo.c
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_ntt.c
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_polynomial.c
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/unit_test.c
)
target_include_directories(${TEST_NAME} PUBLIC include tests)

target_compile_options(${TEST_NAME}
  PRIVATE
  -O2
)
target_link_libraries(${TEST_NAME} PUBLIC runtime)

add_custom_command(
        TARGET ${TEST_NAME}
        POST_BUILD
        COMMAND ${CMAKE_OBJDUMP} -dhS -Mmarch=${ISA} $<TARGET_FILE:${TEST_NAME}> > $<TARGET_FILE:${TEST_NAME}>.s)
