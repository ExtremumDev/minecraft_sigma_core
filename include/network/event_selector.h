#ifndef SELECTOR_H_SENTRY
#define SELECTOR_H_SENTRY

#include <arpa/inet.h>

#include "handler.h"

class EventSelector{
    FdHandler **fd_array;
    int fd_array_size;
    bool run_fl;
    int max_fd;
public:
    EventSelector()
        : fd_array(0), fd_array_size(0), run_fl(true), max_fd(-1) {};
    ~EventSelector();

    void Add(FdHandler *h);
    void Remove(FdHandler *h);
    void StopRun() { run_fl = false; }

    void Run();
};

#endif