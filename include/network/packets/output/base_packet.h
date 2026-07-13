#ifndef BASE_OUTPUT_PACKET_H_SENTRY
#define BASE_OUTPUT_PACKET_H_SENTRY

#include "network/data/buffer.h"

class OutputPacket{
    OutputByteBuffer *buffer;

public:
    OutputPacket() : buffer(0) {}
    void SetBuffer(OutputByteBuffer *b) { buffer = b; }
    virtual int GetPacketID() = 0;
    virtual ~OutputPacket();
    virtual int Write();

private:
    void WritePacketID();
protected:
    OutputByteBuffer *GetBuffer() { return buffer; }
};

#endif