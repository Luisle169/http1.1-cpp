#pragma once
#include <string>
#include <map>

class HttpResponse {
public:
    int status;
    std::string body;
    std::map<std::string, std::string> headers;

    HttpResponse(int s = 200, const std::string& b = "")
        : status(s), body(b) {}

    void setHeader(const std::string& k, const std::string& v) {
        headers[k] = v;
    }

    std::string statusText() const {
        switch (status) {
            case 200: return "OK";
            case 302: return "Found";
            case 401: return "Unauthorized";
            case 404: return "Not Found";
            case 500: return "Internal Server Error";
            default:  return "OK";
        }
    }

    std::string toString() const {
        std::string res =
            "HTTP/1.1 " + std::to_string(status) + " " + statusText() + "\r\n";

        for (auto& [k, v] : headers)
            res += k + ": " + v + "\r\n";

        res +=
            "Content-Length: " + std::to_string(body.size()) + "\r\n"
            "Content-Type: text/html\r\n\r\n" +
            body;

        return res;
    }
};

