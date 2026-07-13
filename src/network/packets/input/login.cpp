#include "network/packets/input/login.h"

#include <unistd.h>

#include "network/packets/utils/read_packet.h"
#include "utils/var_int.h"
#include "utils/string.h"

enum next_state_var {
    next_status = 1,
    next_login = 2
};

InputPacket *input_packets::HandshakePacket::CreatePacket(InputByteBuffer *buffer)
{
    int res, protocol_version;
    char *hostname;
    unsigned short host_port;
    char next_state;

    res = utils::read_next_var_int(protocol_version, buffer);

    if(res == -1)
        return 0;

    res = utils::read_next_string(hostname, buffer);

    if(res == -1)
        return 0;

    res = utils::read_next_integer((char *) &host_port, sizeof(host_port), buffer);

    if(res == -1)
        return 0;

    res = utils::read_next_var_int((int &)next_state, buffer); // I use char for next_state because its only 2 values and will read only lowest digit

    if(res == -1)
        return 0;

    return new HandshakePacket(protocol_version, hostname, host_port, next_state);
}

input_packets::HandshakePacket::HandshakePacket(int protocol_version, char *hostname, unsigned short port, int next_state)
    : next_state(next_state) {}

input_packets::HandshakePacket::~HandshakePacket()
{
    // delete[] this->hostname;
}

void input_packets::HandshakePacket::Process(ClientSession *session)
{
    switch (this->next_state){
        case next_login:
            session->SetState(login_s);
            break;
        case next_status:
            session->SetState(status_s);
            break;
        default:
            break;
    }
}

input_packets::StartLoginPacket *input_packets::StartLoginPacket::CreatePacket(InputByteBuffer *buffer)
{
    int res;
    char *player_name;

    res = utils::read_next_string(player_name, buffer);

    if(res == -1){
        return 0;
    }

    return new input_packets::StartLoginPacket(player_name);
}

input_packets::StartLoginPacket::StartLoginPacket(char *name)
{

}

void input_packets::StartLoginPacket::Process(ClientSession *s)
{
    s->CancelLogin();
}