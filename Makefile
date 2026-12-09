# QNX Neutrino RTOS 8.0 (QNX SDP 8.0) Build Configuration
# Project: PRATHAM AI v2.0 - Voice-Guided Grade-1 FLN Kiosk Server

CC = qcc
TARGET_ARCH ?= gcc_ntox86_64
CFLAGS = -V$(TARGET_ARCH) -O2 -Wall -D_QNX_SOURCE
LDFLAGS = -V$(TARGET_ARCH) -lsocket

SRC = src/pratham_qnx_server.c
BIN = build/pratham_qnx_server

all: $(BIN)

$(BIN): $(SRC)
	mkdir -p build
	$(CC) $(CFLAGS) -o $(BIN) $(SRC) $(LDFLAGS)
	@echo "Successfully built PRATHAM AI v2.0 server for QNX 8.0 ($(TARGET_ARCH))"

aarch64:
	$(MAKE) TARGET_ARCH=gcc_ntoaarch64le

clean:
	rm -rf build

.PHONY: all aarch64 clean
