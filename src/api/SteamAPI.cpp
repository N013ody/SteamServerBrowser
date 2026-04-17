#include "api/SteamAPI.h"
#include "utils/JSONParser.h"
#include "utils/Logger.h"
#include <iostream>
#include <string>
#include <windows.h>
#include <winhttp.h>

SteamAPI::SteamAPI() {
    apiUrl = "https://api.steampowered.com/ISteamApps/GetSDRConfig/v1/?appid=1422450";
}

SteamAPI::~SteamAPI() {
}

ServerData SteamAPI::fetchServerData() {
    ServerData data;
    std::string jsonData = sendHTTPRequest(apiUrl);
    
    if (jsonData.empty()) {
        Logger::logError("Failed to download server data", "Empty response");
        return data;
    }
    
    JSONParser parser;
    data.revision = parser.getRevision(jsonData);
    data.servers = parser.parseServerData(jsonData);
    
    return data;
}

bool SteamAPI::updateServerList() {
    ServerData data = fetchServerData();
    return !data.revision.empty();
}

std::string SteamAPI::sendHTTPRequest(const std::string& url) {
    std::string result;
    
    HINTERNET hSession = NULL;
    HINTERNET hConnect = NULL;
    HINTERNET hRequest = NULL;
    
    DWORD timeout = 60000;
    
    for (int attempt = 0; attempt < 3; attempt++) {
        if (attempt > 0) {
            Logger::log("Retrying connection... Attempt " + std::to_string(attempt + 1));
            Sleep(3000);
        }
        
        Logger::log("Opening WinHTTP session...");
        hSession = WinHttpOpen(L"SteamSeverBrowser/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (!hSession) {
            DWORD error = GetLastError();
            Logger::logError("WinHttpOpen failed", std::to_string(error));
            return result;
        }
        
        Logger::log("Setting timeouts...");
        WinHttpSetTimeouts(hSession, timeout, timeout, timeout, timeout);
        
        Logger::log("Connecting to api.steampowered.com...");
        hConnect = WinHttpConnect(hSession, L"api.steampowered.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (!hConnect) {
            DWORD error = GetLastError();
            Logger::logError("WinHttpConnect failed", std::to_string(error));
            WinHttpCloseHandle(hSession);
            hSession = NULL;
            continue;
        }
        
        Logger::log("Opening request...");
        hRequest = WinHttpOpenRequest(hConnect, L"GET", L"/ISteamApps/GetSDRConfig/v1/?appid=730", NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (!hRequest) {
            DWORD error = GetLastError();
            Logger::logError("WinHttpOpenRequest failed", std::to_string(error));
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            hConnect = NULL;
            hSession = NULL;
            continue;
        }
        
        DWORD securityFlags = SECURITY_FLAG_IGNORE_UNKNOWN_CA | SECURITY_FLAG_IGNORE_CERT_DATE_INVALID | SECURITY_FLAG_IGNORE_CERT_CN_INVALID | SECURITY_FLAG_IGNORE_CERT_WRONG_USAGE;
        WinHttpSetOption(hRequest, WINHTTP_OPTION_SECURITY_FLAGS, &securityFlags, sizeof(securityFlags));
        
        Logger::log("Sending request...");
        if (!WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) {
            DWORD error = GetLastError();
            Logger::logError("WinHttpSendRequest failed", std::to_string(error));
            
            if (error == 12029 || error == 12030 || error == 12031 || error == 12057) {
                WinHttpCloseHandle(hRequest);
                WinHttpCloseHandle(hConnect);
                WinHttpCloseHandle(hSession);
                hRequest = NULL;
                hConnect = NULL;
                hSession = NULL;
                continue;
            } else {
                WinHttpCloseHandle(hRequest);
                WinHttpCloseHandle(hConnect);
                WinHttpCloseHandle(hSession);
                return result;
            }
        }
        
        Logger::log("Receiving response...");
        if (!WinHttpReceiveResponse(hRequest, NULL)) {
            DWORD error = GetLastError();
            Logger::logError("WinHttpReceiveResponse failed", std::to_string(error));
            
            if (error == 12029 || error == 12030 || error == 12031 || error == 12057) {
                WinHttpCloseHandle(hRequest);
                WinHttpCloseHandle(hConnect);
                WinHttpCloseHandle(hSession);
                hRequest = NULL;
                hConnect = NULL;
                hSession = NULL;
                continue;
            } else {
                WinHttpCloseHandle(hRequest);
                WinHttpCloseHandle(hConnect);
                WinHttpCloseHandle(hSession);
                return result;
            }
        }
        
        Logger::log("Reading response data...");
        DWORD bytesRead = 0;
        BYTE buffer[4096];
        do {
            if (!WinHttpReadData(hRequest, buffer, sizeof(buffer), &bytesRead)) {
                Logger::logError("WinHttpReadData failed", std::to_string(GetLastError()));
                break;
            }
            if (bytesRead > 0) {
                result.append(reinterpret_cast<char*>(buffer), bytesRead);
            }
        } while (bytesRead > 0);
        
        Logger::log("Received " + std::to_string(result.size()) + " bytes");
        
        if (!result.empty()) {
            break;
        }
        
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        hRequest = NULL;
        hConnect = NULL;
        hSession = NULL;
    }
    
    if (hRequest) WinHttpCloseHandle(hRequest);
    if (hConnect) WinHttpCloseHandle(hConnect);
    if (hSession) WinHttpCloseHandle(hSession);
    
    return result;
}