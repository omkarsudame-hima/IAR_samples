cmake_minimum_required(VERSION 3.20)

# Use: cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/iar-arm-cortex-m3.cmake
if(NOT CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/cmake/iar-arm-cortex-m3.cmake")
endif()

project(hello_world LANGUAGES C CXX ASM)

set(ICF_FILE "${IAR_TOOLKIT_DIR}/config/generic_cortex.icf" CACHE FILEPATH "IAR linker configuration")

add_executable(hello_world main.cpp startup_cm3.s)

target_compile_options(hello_world PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:--c++ --no_exceptions --no_rtti>
  $<$<COMPILE_LANGUAGE:C>:--cpu=Cortex-M3>
  $<$<COMPILE_LANGUAGE:CXX>:--cpu=Cortex-M3>
  $<$<COMPILE_LANGUAGE:ASM>:--cpu Cortex-M3>
  $<$<COMPILE_LANGUAGE:C,CXX>:-e --endian=little --debug -On>
)

target_link_options(hello_world PRIVATE
  --config "${ICF_FILE}"
  --entry __iar_program_start
  --semihosting
  --map "$<TARGET_FILE_DIR:hello_world>/hello_world.map"
)

set_target_properties(hello_world PROPERTIES LINK_DEPENDS "${ICF_FILE}")
