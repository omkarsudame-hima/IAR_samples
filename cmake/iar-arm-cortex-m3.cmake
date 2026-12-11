# Toolchain file: IAR C/C++ Compiler for Arm, Cortex-M3.
# Select the installation with -DIAR_TOOLKIT_DIR=<...>/arm or the IAR_ARM_TOOLKIT_DIR env var.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

if(NOT IAR_TOOLKIT_DIR)
  if(DEFINED ENV{IAR_ARM_TOOLKIT_DIR})
    set(IAR_TOOLKIT_DIR "$ENV{IAR_ARM_TOOLKIT_DIR}")
  else()
    set(IAR_TOOLKIT_DIR "C:/Program Files/IAR Systems/Embedded Workbench 9.2/arm")
  endif()
endif()
set(IAR_TOOLKIT_DIR "${IAR_TOOLKIT_DIR}" CACHE PATH "IAR Arm toolkit directory (contains bin, config)")

set(CMAKE_C_COMPILER   "${IAR_TOOLKIT_DIR}/bin/iccarm.exe")
set(CMAKE_CXX_COMPILER "${IAR_TOOLKIT_DIR}/bin/iccarm.exe")
set(CMAKE_ASM_COMPILER "${IAR_TOOLKIT_DIR}/bin/iasmarm.exe")

# Avoid linking a test program (needs an .icf)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_EXECUTABLE_SUFFIX ".out")
