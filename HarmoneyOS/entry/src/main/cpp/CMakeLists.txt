cmake_minimum_required(VERSION 3.5.0)
project(DuiLibHarmonyOS)

set(NATIVEAPP_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

if(DEFINED PACKAGE_FIND_FILE)
    include(${PACKAGE_FIND_FILE})
endif()

# ─────────────────────────────────────────────────────────────
# 预编译库统一从 libs/ 下引用（hvigor 标准打包目录）
# ─────────────────────────────────────────────────────────────
set(LIBS_DIR    ${CMAKE_CURRENT_SOURCE_DIR}/../../../libs/arm64-v8a)

# 头文件目录
set(SDL_ROOT     E:/MyLibrary/DuiLib-SDL/3rd/SDL)
set(SDLTTF_ROOT  E:/MyLibrary/DuiLib-SDL/3rd/SDL_ttf)
set(DUILIB_ROOT  E:/MyLibrary/DuiLib-SDL/DuiLib)

include_directories(
    ${NATIVEAPP_ROOT_PATH}
    ${SDL_ROOT}/include
    ${SDLTTF_ROOT}/include
    ${DUILIB_ROOT}
)

# ─────────────────────────────────────────────────────────────
# IMPORTED 目标：路径指向 libs/，不指向外部构建目录
# ─────────────────────────────────────────────────────────────
add_library(SDL3 SHARED IMPORTED)
set_target_properties(SDL3 PROPERTIES
    IMPORTED_LOCATION ${LIBS_DIR}/libSDL3.so)

add_library(SDL3_ttf SHARED IMPORTED)
set_target_properties(SDL3_ttf PROPERTIES
    IMPORTED_LOCATION ${LIBS_DIR}/libSDL3_ttf.so)

add_library(DuiLib SHARED IMPORTED)
set_target_properties(DuiLib PROPERTIES
    IMPORTED_LOCATION ${LIBS_DIR}/libDuiLib.so)

# ─────────────────────────────────────────────────────────────
# 应用代码
# ─────────────────────────────────────────────────────────────
add_library(main SHARED
    main.cpp
    napi_init.cpp
    App.cpp
    MainFrame.cpp
)

target_compile_definitions(main PRIVATE DUILIB_SDL _DEBUG)

target_link_libraries(main PUBLIC
    SDL3
    SDL3_ttf
    DuiLib
    libace_napi.z.so
    libhilog_ndk.z.so
)