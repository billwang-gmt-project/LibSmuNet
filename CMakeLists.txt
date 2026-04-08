cmake_minimum_required(VERSION 3.20)
project(LibSmuNet LANGUAGES CXX)

# ── vcpkg integration ──────────────────────────────────────────
# Pass -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake
find_package(libsmu REQUIRED CONFIG)
find_package(libusb CONFIG)

# ── C++/CLI shared library (.dll) ──────────────────────────────
set(CMAKE_CXX_STANDARD 17)

add_library(LibSmuNet SHARED
    src/Enums.h
    src/SmuSignal.h    src/SmuSignal.cpp
    src/SmuDevice.h    src/SmuDevice.cpp
    src/SmuSession.h   src/SmuSession.cpp
)

# Enable C++/CLI (managed extensions)
set_target_properties(LibSmuNet PROPERTIES
    COMMON_LANGUAGE_RUNTIME ""          # mixed mode (native + managed)
    DOTNET_TARGET_FRAMEWORK "net10.0"   # match GmtTestToolV2
    VS_GLOBAL_CLRSupport "true"
)

target_compile_options(LibSmuNet PRIVATE /clr)

target_include_directories(LibSmuNet PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(LibSmuNet PRIVATE
    libsmu::libsmu
)

# ── install ────────────────────────────────────────────────────
install(TARGETS LibSmuNet
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
)
