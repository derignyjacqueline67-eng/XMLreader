cmake_minimum_required(VERSION 3.16)
project(XmlReader VERSION 1.0.0 LANGUAGES CXX)

# C++ 标准设置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Windows 平台 UTF-8 编码支持
if(MSVC)
    add_compile_options(/utf-8)
endif()

# ============================================
# XmlReader 静态库
# ============================================
add_library(xmlreader_static STATIC
    XmlReader.cpp
    XmlReader.h
    tinyxml2.cpp
    tinyxml2.h
)

target_include_directories(xmlreader_static PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============================================
# 示例程序
# ============================================
add_executable(exidxmldemo
    exidxmldemo.cpp
)

# 链接 XmlReader 库
target_link_libraries(exidxmldemo PRIVATE xmlreader_static)

# 设置为控制台程序
set_target_properties(exidxmldemo PROPERTIES
    WIN32_EXECUTABLE FALSE
)

# ============================================
# 安装规则（可选）
# ============================================
install(TARGETS xmlreader_static exidxmldemo
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES XmlReader.h tinyxml2.h
    DESTINATION include
)

# ============================================
# 输出信息
# ============================================
message(STATUS "XmlReader 项目配置完成")
message(STATUS "  - 静态库: xmlreader_static")
message(STATUS "  - 示例程序: exidxmldemo")
