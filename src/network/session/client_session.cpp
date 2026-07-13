#include "network/session/client_session.h"

#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

#include "utils/var_int.h"

#include "network/packets/input/base_packet.h"
#include "network/packets/output/login.h"

#include "network/server.h"
#include "network/data/buffer.h"

#define PACKET_LENGTH_SIZE 5
#define BASE_BUFFER_SIZE 1024

void print_buffer(char *buf, int buf_size)
{
    for(int i = 0; i < buf_size; i++){
        printf("%hhx ", buf[i]);
    }
}

void ClientSession::Handle(bool rd, bool wr)
{
    if(!rd){
        CloseSession();
        return;
    }
    int res, fd = GetFd();
    switch (this->current_state){
        case waiting_new_packet:
            buffer = new char[PACKET_LENGTH_SIZE];

            res = read(fd, buffer, PACKET_LENGTH_SIZE);
            putchar('\n');
            if(res <  1){
                CloseSession();
                return;
            }
            
            this->data_size = res;
            this->TryReadPacketLength();
            
            return;
        case waiting_packet_length:
            res = read(fd, buffer + data_size, PACKET_LENGTH_SIZE - data_size);
            
            if(res <  1){
                CloseSession();
            }

            this->data_size += res;
            this->TryReadPacketLength();
            break;
        case waiting_rest_of_packet:
            res = read(fd, buffer + data_size, packet_length - data_size);

            if(res < 1){
                delete[] buffer;
                CloseSession();
                return;
            }

            data_size += res;

            if(data_size < packet_length){
                return; // Waiting whole packet
            }
            break;
        
        default:
            return;
    }

    InputByteBuffer buffer_obj(buffer, data_size);

    int packet_id;

    res = buffer_obj.ReadVarInt(packet_id);

    if(res == -1){
        write(2, "Invalid packet: invalid packet ID\n", 34);
        CloseSession();
        return;
    }

    InputPacket *new_packet = pm->CreatePacketObject(this->state, packet_id, &buffer_obj);

    if(new_packet == 0){
        delete[] buffer;
        this->CloseSession();
        return;
    }

    this->current_state = waiting_new_packet;

    new_packet->Process(this);

    delete new_packet;
}

void ClientSession::TryReadPacketLength()
{
    int res, packet_length;
    res = parse_var_int(&packet_length, this->buffer, this->data_size);

    if(res == -1){
        if(errno == EAGAIN){
            this->data_size = res;
            this->current_state = waiting_packet_length;
            return;
        }else if( errno == EINVAL){
            delete[] buffer;
            CloseSession();
            return;
        }
    }
    
    this->packet_length = packet_length;
    char *new_buffer = new char[packet_length];

    if(res < data_size){ // In buffer last bytes related to data part -> copy this bytes to new buff
        memcpy(new_buffer, buffer + res, data_size - res);
        this->data_size = data_size - res;
    } else{
        this->data_size = 0;
    }

    delete[] buffer;

    this->buffer = new_buffer;
    this->current_state = waiting_rest_of_packet;
}

void ClientSession::CloseSession()
{
    server->RemoveSession(this);
}

void ClientSession::CancelLogin()
{
    output_packets::CancelLoginPacket *p = new output_packets::CancelLoginPacket();

    SendPacket(p);
    CloseSession();
}

void ClientSession::SendPacket(OutputPacket *p)
{
    int res, size, fd = GetFd();
    ssize_t data_size;
    char packet_length_buffer[max_var_int_size];
    OutputByteBuffer buffer;

    p->SetBuffer(&buffer);
    p->Write();

    data_size = buffer.GetDataSize();

    size = write_var_int(data_size, packet_length_buffer);
    
    res = write(fd, packet_length_buffer, size);
    res = write(fd, buffer.GetBuffer(), data_size);
}