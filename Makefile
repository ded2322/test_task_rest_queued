CXX = g++
CXXFLAGS = -std=c++17 -I.
LDFLAGS = -pthread

all: test_sender server

# Main task - test program for RestSender
test_sender: test_sender.cpp rest_sender.h include/httplib.h include/json.hpp
	$(CXX) $(CXXFLAGS) test_sender.cpp $(LDFLAGS) -o test_sender

# HTTP server for testing (receives requests)
server: main.cpp tcp_server.h endpoints.h
	$(CXX) $(CXXFLAGS) main.cpp $(LDFLAGS) -o server

clean:
	rm -f test_sender server

.PHONY: all clean