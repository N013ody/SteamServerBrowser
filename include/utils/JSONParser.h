#ifndef JSONPARSER_H
#define JSONPARSER_H

#include <string>
#include <map>
#include <vector>

class JSONParser {
public:
    JSONParser();
    ~JSONParser();

    std::map<std::string, std::vector<std::string>> parseServerData(const std::string& jsonData);
    std::string getRevision(const std::string& jsonData);

private:
};

#endif // JSONPARSER_H