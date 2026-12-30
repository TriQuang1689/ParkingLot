cmake_minimum_required(VERSION 3.16)
project(QuanLyBaiDoXe LANGUAGES CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "Khong build truc tiep trong thu muc goc! Hay dung: cmake -S . -B build")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build mode" FORCE)
endif()

if(MSVC)
    add_compile_options(/utf-8 /W4 "$<$<CONFIG:Debug>:/WX>")
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -pedantic -Wall -Wextra -Wnon-virtual-dtor
        "$<$<CONFIG:Debug>:-Werror;-g;-O0>"
        "$<$<CONFIG:Release>:-O3;-DNDEBUG>"
    )
endif()

set(CORE_SOURCES
    src/ViTriDo.cpp
    src/VeGuiXe.cpp
    src/PhuongTien.cpp
    src/OTo.cpp
    src/XeTai.cpp
    src/MoTo.cpp
    src/DangKyVeThang.cpp
    src/BaiDoXe_VaoRa.cpp
    src/BaiDoXe_VeThang.cpp
    src/BaiDoXe_ThongKe.cpp
    src/LuuTruCSV.cpp
)

add_executable(QuanLyBaiDoXe src/main.cpp ${CORE_SOURCES})
target_include_directories(QuanLyBaiDoXe PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(test_app tests/test_main.cpp ${CORE_SOURCES})
target_include_directories(test_app PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

enable_testing()
add_test(NAME AutoTests COMMAND test_app WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
