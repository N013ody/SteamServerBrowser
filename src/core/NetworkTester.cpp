#include "core/NetworkTester.h"
#include "utils/Logger.h"
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <cstdio>
#include <cstring>
#include <regex>

NetworkTester::NetworkTester() {
}

NetworkTester::~NetworkTester() {
}

int NetworkTester::pingServer(const std::string& ipAddress, int timeout) {
    if (!isIPv4(ipAddress) && !isIPv6(ipAddress)) {
        return -1;
    }

    std::string command = "ping -n 1 -w " + std::to_string(timeout) + " " + ipAddress;

    FILE* pipe = _popen(command.c_str(), "r");
    if (!pipe) {
        return -1;
    }

    char buffer[256];
    std::string result = "";
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }

    int exitCode = _pclose(pipe);

    if (result.find("TTL") == std::string::npos && result.find("ttl") == std::string::npos) {
        return -1;
    }

    int pingTime = -1;

    try {
        std::regex timeRegex("(\\d+)\\s*ms");
        std::smatch match;
        
        if (std::regex_search(result, match, timeRegex)) {
            pingTime = std::stoi(match[1].str());
            return pingTime;
        }
        
        std::regex lessThanRegex("<\\s*(\\d+)\\s*ms");
        if (std::regex_search(result, match, lessThanRegex)) {
            pingTime = std::stoi(match[1].str());
            return pingTime;
        }
    } catch (...) {
    }

    size_t msPos = result.find("ms");
    if (msPos != std::string::npos) {
        size_t numEnd = msPos - 1;
        while (numEnd > 0 && isdigit(result[numEnd])) {
            numEnd--;
        }
        numEnd++;

        std::string timeStr = result.substr(numEnd, msPos - numEnd);
        if (!timeStr.empty()) {
            try {
                pingTime = std::stoi(timeStr);
                return pingTime;
            } catch (...) {
            }
        }
    }

    if (pingTime == -1) {
        return 0;
    }

    return -1;
}

std::map<std::string, int> NetworkTester::pingMultipleServers(const std::vector<std::string>& servers) {
    std::map<std::string, int> results;

    for (const std::string& server : servers) {
        int pingTime = pingServer(server);
        results[server] = pingTime;
    }

    return results;
}

bool NetworkTester::isIPv4(const std::string& address) {
    int parts[4];
    int count = sscanf(address.c_str(), "%d.%d.%d.%d", &parts[0], &parts[1], &parts[2], &parts[3]);
    if (count != 4) return false;

    for (int i = 0; i < 4; i++) {
        if (parts[i] < 0 || parts[i] > 255) return false;
    }

    return true;
}

bool NetworkTester::isIPv6(const std::string& address) {
    if (address.find(':') != std::string::npos) {
        return true;
    } else {
        return false;
    }
}