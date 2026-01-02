#pragma once
#include <vector>
#include <queue>
#include <thread>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include "http/HttpRequest.h"
#include "http/HttpResponse.h"
#include "router/Router.h"
#include <unordered_map>

static std::unordered_map<int, std::string> writeBuffer;
static std::unordered_map<int, size_t> writeOffset;

class Server {
private:
    int port;
    int listen_fd;
    int epoll_fd;
    bool running;

//====MULTITHREAD======
    std::jthread worker;
    std::queue<int> taskQueue;

    Router router;

public:
    Server(int port) : port(port), running(true)
    {}

    ~Server() {
        running = false;
        close(listen_fd);
        close(epoll_fd);
    }

    void run() {
        this->worker = std::jthread(&Server::_run, this);
    }

private:
    //=======REQUEST FLOW=========
    void _run() {
        setupSocket();
        setupEpoll();

        epoll_event events[1024];

        while (running) {
            int n = epoll_wait(epoll_fd, events, 1024, -1);
            for (int i = 0; i < n; ++i) {
                if (events[i].data.fd == listen_fd && (events[i].events & EPOLLIN)) {
                    acceptClient();
                } else {
                    handleClient(events[i].data.fd,events[i].events);
                }
            }
        }
    }

    void setupSocket() {
        listen_fd = socket(AF_INET, SOCK_STREAM, 0);
        setNonBlocking(listen_fd);
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = INADDR_ANY;
        addr.sin_port = htons(port);

        bind(listen_fd, (sockaddr*)&addr, sizeof(addr));
        listen(listen_fd, SOMAXCONN);
    }
    

void setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void setupEpoll() {
    epoll_fd = epoll_create1(0);

    epoll_event ev{};
    ev.events = EPOLLIN | EPOLLET | EPOLLHUP | EPOLLERR;
    ev.data.fd = listen_fd;

    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &ev);
}

//========NHAN CONNECTION=========
    void acceptClient() {
        int client_fd = accept(listen_fd, nullptr, nullptr);
        setNonBlocking(client_fd);
        epoll_event ev{};
        ev.events = EPOLLIN | EPOLLOUT | EPOLLET | EPOLLHUP | EPOLLERR;
        ev.data.fd = client_fd;

        epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &ev);
    }

//=======XU LY REQUEST=========
    void handleClient(int fd, uint32_t events) 
    {
        std::string data;
        if(events & EPOLLIN) {
            char buf[4096];
            while (true) 
            {
                ssize_t len = recv(fd, buf, sizeof(buf), 0);
                if (len > 0) {
                    data.append(buf, len);
                }

                else if (len == 0) {
                    close(fd);
                    return;
                }
                else {
                    if (errno == EAGAIN || errno == EWOULDBLOCK)
                        break;
                    close(fd);
                    return;
                }
            }
            if (data.empty()) return;
        }

    // ================= EPOLLOUT =================
        if (events & EPOLLOUT) {
            if (data.empty()) {
                return;
            }

            HttpRequest req(data.c_str());
            HttpResponse res = router.route(req);
            std::string response = res.toString();
                ssize_t sent = send(fd, response.c_str(), response.size(), 0);

            //  GỬI HẾT
            if (sent == (ssize_t)response.size()) {
                return;
            }
        }
    }
};
