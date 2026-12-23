cmake_minimum_required(VERSION 3.15)
project(pkixops_crypto_core_seed C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(JNI REQUIRED)

add_library(seedcore SHARED
  src/seed.c
  src/seed_cbc.c
  src/jni_bridge.c
)

target_include_directories(seedcore PRIVATE
  include
  ${JNI_INCLUDE_DIRS}
)

# JNI_LIBRARIES(libjvm/libjawt)는 링크하지 않는다 — 이 라이브러리는 이미 떠 있는 JVM
# 프로세스 안으로 System.load() 되는 쪽이라, (*env)->... 호출만으로 충분하고
# libjvm을 직접 링크하면 추출된 임시 경로에서 @rpath를 못 찾아 로드가 실패할 수 있다.

set_target_properties(seedcore PROPERTIES
  PREFIX "lib"
  OUTPUT_NAME "seedcore"
)

# Windows는 .dll에 보통 "lib" 접두어를 안 붙이는 관례를 따른다.
if(WIN32)
  set_target_properties(seedcore PROPERTIES PREFIX "")
endif()
