#include <stdio.h>
#include <stdlib.h>

#include "network/server.h"
#include "network/event_selector.h"

int main(int argc, char **argv)
{
    if(argc < 3){
        perror("Not enough arguments\n");
        return 1;
    }
    PacketManager packet_manager;
    EventSelector event_selector;

    MinecraftServer *server = MinecraftServer::CreateServer(
        argv[1], atoi(argv[2]), &event_selector, &packet_manager
    );

    if(server == 0){
        perror("Invalid server address");
        return 1;
    }

    event_selector.Add(server);

    event_selector.Run();

    return 0;
}
