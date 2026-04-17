cmake_minimum_required(VERSION 3.10)
project(SteamServerBrowser)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# 查找第三方库
# find_package(CURL REQUIRED)
# find_package(nlohmann_json REQUIRED)

# 使用 WinHTTP 库

# 源文件
set(SOURCES
    src/core/ServerManager.cpp
    src/core/FirewallController.cpp
    src/core/NetworkTester.cpp
    src/core/ConfigManager.cpp
    src/api/SteamAPI.cpp
    src/utils/JSONParser.cpp
    src/utils/Logger.cpp
    src/main.cpp
)

# 头文件
set(HEADERS
    include/core/ServerManager.h
    include/core/FirewallController.h
    include/core/NetworkTester.h
    include/core/ConfigManager.h
    include/api/SteamAPI.h
    include/utils/JSONParser.h
    include/utils/Logger.h
)

add_executable(SteamServerBrowser ${SOURCES} ${HEADERS})

# 链接库
target_link_libraries(SteamServerBrowser Winhttp)

# 安装配置
install(TARGETS SteamServerBrowser DESTINATION bin)