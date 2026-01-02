#include <sys/epoll.h>

class Epoll {
    int epfd;
public:
    Epoll() { epfd = epoll_create1(0); }
    void add(int fd) {
        epoll_event ev{};
        ev.events = EPOLLIN | EPOLLET;
        ev.data.fd = fd;
        epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev);
    }
    int wait(epoll_event* events, int max) {
        return epoll_wait(epfd, events, max, -1);
    }
};