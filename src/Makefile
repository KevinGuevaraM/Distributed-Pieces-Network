# Linux Makefile
#

CC  := gcc
CXX := g++
CFLAGS := -g -c
CXXFLAGS := -g -c 
LDFLAGS := 
DEPS := Socket.h
BUILD_DIR := build
BIN_DIR := bin
TARGETS := Intermediary.out

ALL := $(TARGETS)
$(info $$TARGETS = $(TARGETS))

$(shell mkdir -p $(BUILD_DIR) $(BIN_DIR))

%.o: %.cc $(DEPS)
	$(CXX) $(CXXFLAGS) $< -o $(BUILD_DIR)/$@

%.out: %.o VSocket.o Socket.o
	$(info $$^ = $^)
	$(CXX) $^ Socket.o $(LDFLAGS) -o $^

figure.o: figure_manager/figure.cpp
	$(CXX) $(CXXFLAGS) $< -o $(BUILD_DIR)/$@

Intermediary.out:	Intermediary.o VSocket.o Socket.o 
	$(CXX) $(BUILD_DIR)/Intermediary.o -pthread $(BUILD_DIR)/VSocket.o $(BUILD_DIR)/Socket.o $(LDFLAGS) -o $(BIN_DIR)/$@

Client.out:	Client.o VSocket.o Socket.o figure.o
	$(CXX) $(BUILD_DIR)/Client.o $(BUILD_DIR)/VSocket.o $(BUILD_DIR)/Socket.o $(BUILD_DIR)/figure.o $(LDFLAGS) -o $(BIN_DIR)/$@

pieces.out:	pieces.o VSocket.o Socket.o figure.o
	$(CXX) $(BUILD_DIR)/pieces.o $(BUILD_DIR)/VSocket.o $(BUILD_DIR)/Socket.o $(BUILD_DIR)/figure.o $(LDFLAGS) -o $(BIN_DIR)/$@

clean:
	rm -rf bin build


