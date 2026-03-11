cmake_minimum_required(VERSION 3.20)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
  else()
    message(FATAL_ERROR "Please define VITASDK to point to your SDK path!")
  endif()
endif()

project(akbfix)
include("${VITASDK}/share/vita.cmake" REQUIRED)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wl,-q -Wall -fshort-wchar -O3 -std=gnu99")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -fno-rtti -fno-exceptions")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(user
  src/main.c
)

target_include_directories(user
  PRIVATE "${CMAKE_SOURCE_DIR}/include"
)

target_link_libraries(user
  taihen_stub
  SceLibKernel_stub
  SceKernelModulemgr_stub
  SceIofilemgr_stub
)

set_target_properties(user
  PROPERTIES LINK_FLAGS "-nostdlib"
)

vita_create_self(akbfix.suprx user
  UNSAFE
  CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/user.yml
)
