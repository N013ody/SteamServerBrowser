# Steam Server Browser

A C++ implementation of CS2 Server Picker, a tool for managing Counter-Strike 2 server connections through Windows firewall rules.

## Features

- Fetch server data from Steam API
- Test server latency via ping
- Block/unblock servers using Windows firewall rules
- Save and load server presets
- Cluster servers by geographical location

## Dependencies

- C++17 or higher
- CMake 3.10 or higher
- libcurl (for HTTP requests)
- nlohmann/json (for JSON parsing)

## Build Instructions

1. Install the required dependencies
2. Clone the repository
3. Create a build directory
4. Run CMake and build the project

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Usage

1. Run the application with administrator privileges (required for firewall modifications)
2. Fetch server data from Steam API
3. View server list and ping results
4. Block unwanted servers
5. Save presets for future use

## Project Structure

```
SteamSeverBrowser/
├── src/
│   ├── core/          # Core functionality
│   ├── api/           # API interaction
│   ├── utils/         # Utility functions
│   └── main.cpp       # Main entry point
├── include/           # Header files
├── tests/             # Test files
├── CMakeLists.txt     # CMake configuration
└── README.md          # This file
```

## License

MIT License
