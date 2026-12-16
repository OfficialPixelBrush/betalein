/*
 * Copyright (c) 2026, Pixel Brush <pixelbrush.dev>
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 *
*/

#pragma once

#include "packets.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

struct Network {
    int clientSocket;

    bool Connect(int _ip, short _port) {
        clientSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (clientSocket < 0)
            return false;
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(_port);
        addr.sin_addr.s_addr = htonl(_ip);
        return true;
    }

    bool Disconnect() {
        close(clientSocket);
        return true;
    }

    template<typename T>
    bool Send(const T& packet) {
        PacketWriter writer;

        packet.Serialize(writer);

        size_t sent = 0;

        while (sent < writer.buffer.size()) {
            ssize_t result = send(
                clientSocket,
                writer.buffer.data() + sent,
                writer.buffer.size() - sent,
                0
            );

            if (result <= 0)
                return false;

            sent += result;
        }

        return true;
    }

    bool Receive() {
        char buffer[1024] = { 0 };
        ssize_t receivedBytes = recv(clientSocket, buffer, sizeof(buffer), 0) > 0;
        std::cout << "Data from server: " << buffer << std::endl;
        return receivedBytes > 0;
    }
};