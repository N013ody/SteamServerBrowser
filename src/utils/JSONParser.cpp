#include "utils/JSONParser.h"
#include "utils/Logger.h"
#include <string>
#include <map>
#include <vector>

JSONParser::JSONParser() {
}

JSONParser::~JSONParser() {
}

std::map<std::string, std::vector<std::string>> JSONParser::parseServerData(const std::string& jsonData) {
    std::map<std::string, std::vector<std::string>> servers;

    try {
        Logger::log("JSON data length: " + std::to_string(jsonData.size()));
        
        size_t popsStart = jsonData.find("\"pops\"");
        if (popsStart == std::string::npos) {
            Logger::logError("JSON parsing failed", "pops not found");
            return servers;
        }

        size_t popsOpen = jsonData.find("{", popsStart);
        if (popsOpen == std::string::npos) {
            Logger::logError("JSON parsing failed", "pops open brace not found");
            return servers;
        }

        size_t popsClose = jsonData.rfind("}");
        if (popsClose == std::string::npos) {
            Logger::logError("JSON parsing failed", "pops close brace not found");
            return servers;
        }

        std::string popsContent = jsonData.substr(popsOpen + 1, popsClose - popsOpen - 1);
        Logger::log("pops content length: " + std::to_string(popsContent.size()));

        size_t pos = 0;
        int serverCount = 0;
        
        while (pos < popsContent.size()) {
            size_t nameStart = popsContent.find("\"", pos);
            if (nameStart == std::string::npos) break;

            size_t nameEnd = popsContent.find("\"", nameStart + 1);
            if (nameEnd == std::string::npos) break;

            std::string popName = popsContent.substr(nameStart + 1, nameEnd - nameStart - 1);
            pos = nameEnd + 1;

            size_t serverOpen = popsContent.find("{", pos);
            size_t serverClose = popsContent.find("}", pos);
            if (serverOpen == std::string::npos || serverClose == std::string::npos) break;

            std::string serverContent = popsContent.substr(serverOpen + 1, serverClose - serverOpen - 1);

            std::string serverName = popName;
            size_t descStart = serverContent.find("\"desc\"");
            if (descStart != std::string::npos) {
                size_t descColon = serverContent.find(":", descStart);
                size_t descQuote1 = serverContent.find("\"", descColon);
                size_t descQuote2 = serverContent.find("\"", descQuote1 + 1);
                if (descQuote1 != std::string::npos && descQuote2 != std::string::npos) {
                    std::string desc = serverContent.substr(descQuote1 + 1, descQuote2 - descQuote1 - 1);
                    serverName = desc + " (" + popName + ")";
                }
            }

            std::vector<std::string> ipAddresses;
            size_t relaysStart = serverContent.find("\"relays\"");
            if (relaysStart != std::string::npos) {
                size_t relaysBracket = serverContent.find("[", relaysStart);
                size_t relaysClose = serverContent.find("]", relaysStart);

                if (relaysBracket != std::string::npos && relaysClose != std::string::npos) {
                    std::string relaysContent = serverContent.substr(relaysBracket + 1, relaysClose - relaysBracket - 1);

                    size_t ipv4Pos = 0;
                    while (ipv4Pos < relaysContent.size()) {
                        size_t ipv4Start = relaysContent.find("\"ipv4\"", ipv4Pos);
                        if (ipv4Start == std::string::npos) break;

                        size_t colon = relaysContent.find(":", ipv4Start);
                        size_t quote1 = relaysContent.find("\"", colon);
                        size_t quote2 = relaysContent.find("\"", quote1 + 1);

                        if (quote1 != std::string::npos && quote2 != std::string::npos) {
                            std::string ipv4 = relaysContent.substr(quote1 + 1, quote2 - quote1 - 1);
                            ipAddresses.push_back(ipv4);
                            ipv4Pos = quote2 + 1;
                        } else {
                            break;
                        }
                    }
                }
            }

            if (!ipAddresses.empty()) {
                servers[serverName] = ipAddresses;
                serverCount++;
                Logger::log("Found server: " + serverName + " with " + std::to_string(ipAddresses.size()) + " IPs");
            }

            pos = serverClose + 1;
        }
        
        Logger::log("Total servers parsed: " + std::to_string(serverCount));
    } catch (const std::exception& e) {
        Logger::logError("Failed to parse JSON", e.what());
    }

    return servers;
}

std::string JSONParser::getRevision(const std::string& jsonData) {
    try {
        size_t revStart = jsonData.find("\"revision\"");
        if (revStart == std::string::npos) {
            return "";
        }

        size_t colon = jsonData.find(":", revStart);
        size_t quote1 = jsonData.find("\"", colon);
        size_t quote2 = jsonData.find("\"", quote1 + 1);

        if (quote1 != std::string::npos && quote2 != std::string::npos) {
            return jsonData.substr(quote1 + 1, quote2 - quote1 - 1);
        }
    } catch (const std::exception& e) {
        Logger::logError("Failed to get revision", e.what());
    }

    return "";
}