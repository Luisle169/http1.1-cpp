#include "./http/HttpRequest.h"
#include "./http/HttpResponse.h"
class AuthController {
public:
    static HttpResponse login(const HttpRequest&) {
        return {200, "<h1>Login OK</h1>"};
    }
    static HttpResponse logout(const HttpRequest&) {
        return {200, "<h1>Logout OK</h1>"};
    }
};