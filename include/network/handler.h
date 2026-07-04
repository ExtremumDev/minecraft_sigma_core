#ifndef FD_HANDLER_H_SENTRY
#define FD_HANDLER_H_SENTRY

class FdHandler{
    int sockfd;

public:
    FdHandler(int socket_fd) : sockfd(socket_fd) {};

    virtual void Handle(bool rd, bool wr) = 0;
    virtual bool HaveRead() { return true; }
    virtual bool HaveWrite() { return false; }

    int GetFd() { return sockfd; }
};


#endif