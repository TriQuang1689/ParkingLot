cmake_minimum_required(VERSION 3.16)
project(QuanLyBaiDoXe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(QuanLyBaiDoXe
    src/main.cpp

    src/PhuongTien.cpp
    src/NguoiDung.cpp
    src/DangKyVeThang.cpp
    src/BaiDoXe_VeThang.cpp

    # Stub phuc vu build/test doc lap phan TV3 (thay bang file that khi ghep TV1/TV2/TV4)
    src/BaiDoXe_Stub.cpp
)

target_include_directories(QuanLyBaiDoXe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(QuanLyBaiDoXe PRIVATE /W4 /utf-8)
else()
    target_compile_options(QuanLyBaiDoXe PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data")
    add_custom_command(TARGET QuanLyBaiDoXe POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/data"
            "$<TARGET_FILE_DIR:QuanLyBaiDoXe>/data"
    )
endif()
