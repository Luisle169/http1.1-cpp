#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#pragma once
#include <string>
#include <unordered_map>
#include <sstream>

class HttpRequest {
public:
    std::string method;
    std::string path;
    std::string body;
    std::unordered_map<std::string, std::string> headers;

    HttpRequest(const std::string& raw) {
        parse(raw);
    }

private:
    void parse(const std::string& raw) {
        std::istringstream stream(raw);
        std::string line;

        // ===== Request line =====
        std::getline(stream, line);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        std::istringstream rl(line);
        rl >> method >> path;

        // ===== Headers =====
        while (std::getline(stream, line)) {
            if (line == "\r" || line == "")
                break;

            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            auto pos = line.find(':');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                if (!value.empty() && value[0] == ' ')
                    value.erase(0, 1);
                headers[key] = value;
            }
        }

        // ===== Body =====
        body.assign(
            std::istreambuf_iterator<char>(stream),
            std::istreambuf_iterator<char>()
        );
    }
};



#endif

