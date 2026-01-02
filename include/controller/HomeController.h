#include <http/HttpResponse.h>
class HomeController {
public:
    static HttpResponse index (const HttpRequest&) {
        return {200, "<h1>Home Page</h1>"};
    }
};