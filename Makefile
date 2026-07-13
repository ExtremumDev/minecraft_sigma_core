CXX = g++
CXXFLAGS = -g -Wall -Iinclude

SRCMODULES = src/utils/var_int.cpp src/network/server.cpp \
 src/network/session/client_session.cpp src/network/packets/input/base_packet.cpp \
 src/network/event_selector.cpp \
 src/network/packets/input/login.cpp src/network/data/buffer.cpp \
 src/network/packets/output/base_packet.cpp src/network/packets/output/login.cpp \
 src/utils/string.cpp src/network/packets/utils/read_packet.cpp src/network/packets/packet_manager.cpp \


OBJMODULES = $(SRCMODULES:.c=.o)

%.o: src/%.cpp include/%.h
	$(CXX) $(CXXFLAGS) $< -o $@

bin/prog: src/main.cpp $(OBJMODULES)
	$(CXX) $(CXXFLAGS) $^ -o $@