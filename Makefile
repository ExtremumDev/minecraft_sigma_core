CXX = g++
CXXFLAGS = -g -Wall -I include

SRCMODULES = src/main.cpp src/utils/var_int.cpp src/network/server.cpp \
 src/network/session/client_session.cpp src/network/packets/base_packet.cpp \
 src/network/packets/income.cpp
OBJMODULES = $(SRCMODULES:.c=.o)

%.o: %.cpp %.h
	$(CXX) $(CXXFLAGS) $< -o $@

bin/prog: src/main.cpp $(OBJMODULES)
	$(CXX) $(CXXFLAGS) $^ -o $@