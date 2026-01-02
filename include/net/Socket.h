#include <unistd.h>
class Socket{
public:
    int fd;
    Socket(int fd= -1): fd(fd) {}
    ~Socket() {if (fd != -1) close(fd);}
};