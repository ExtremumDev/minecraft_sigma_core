#include "network/event_selector.h"

#include <netinet/in.h>
#include <sys/select.h>

#include <errno.h>

#define MIN_FD_ARRAY_SIZE 10

void EventSelector::Add(FdHandler *h)
{
    int i, fd = h->GetFd();
    if(!fd_array){
        this->fd_array_size = MIN_FD_ARRAY_SIZE;
        this->fd_array = new FdHandler*[MIN_FD_ARRAY_SIZE];

        for(i = 0; i < this->fd_array_size; i++){
            fd_array[i] = 0;
        }
    }

    if(fd_array_size <= fd){
        FdHandler **tmp = new FdHandler*[fd + 1];
        int new_array_size = fd + 1;

        for(i = 0; i < new_array_size; i++){
            if(i < this->fd_array_size){
                tmp[i] = this->fd_array[i];
            } else {
                tmp[i] = 0;
            }
        }
        this->fd_array_size = new_array_size;
        
        delete[] this->fd_array;

        this->fd_array = tmp;
    }

    if(fd > max_fd){
        max_fd = fd;
    }

    fd_array[fd] = h;

}

void EventSelector::Remove(FdHandler *h)
{
    int fd = h->GetFd();

    if(fd >= fd_array_size || fd_array[fd] != h){
        return;
    }

    if(fd == max_fd){
        int i;
        for(i = fd_array_size - 1; i >= 0; i--){
            if(fd_array[i] != 0){
                max_fd = fd_array[i]->GetFd();
                break;
            }
        }
    }

    fd_array[fd] = 0;
}

void EventSelector::Run()
{
    run_fl = true;

    do {
        int i, call_status;
        fd_set rdfs, wrfs;

        for(i = 0; i < fd_array_size; i++){
            if(fd_array[i]){
                if(fd_array[i]->HaveRead()){
                    FD_SET(fd_array[i]->GetFd(), &rdfs);
                }

                if(fd_array[i]->HaveWrite()){
                    FD_SET(fd_array[i]->GetFd(), &wrfs);
                }
            }
        }

        call_status = select(max_fd + 1, &rdfs, &wrfs, 0, 0);

        if(call_status == -1){
            if(errno == EINTR){
                continue;
            } else{
                break;
            }
        }

        if(call_status > 0){
            for(i = 0; i < fd_array_size; i++){
                if(!fd_array[i]){
                    continue;
                }
                bool r = FD_ISSET(fd_array[i]->GetFd(), &rdfs);
                bool w = FD_ISSET(fd_array[i]->GetFd(), &wrfs);

                if(r || w){
                    fd_array[i]->Handle(r, w);
                }
            }
        }

    } while(run_fl);
}

EventSelector::~EventSelector()
{
    
}