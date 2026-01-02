#include "Server.h"

class HttpServer
{
public:
    HttpServer() = default;
    void run()
    {
        for (int i = 0; i < std::thread::hardware_concurrency(); ++i) {
            Server* server = new Server(8080);
            server->run();
            this->workers.push_back(server);
        }

        while (getchar() != 'q');

        for (int i = 0; i < this->workers.size(); ++i) {
            delete workers[i];
        }
    }
private:
    std::vector<Server*> workers;
};