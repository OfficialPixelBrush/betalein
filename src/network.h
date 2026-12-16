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
#include <queue>
#include <iostream>
#include <memory>

struct Network {
    int clientSocket = -1;
    std::queue<uint8_t> receiveBuffer;

    bool Connect(int _ip, short _port) {
        clientSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (clientSocket < 0)
            return false;
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(_port);
        addr.sin_addr.s_addr = htonl(_ip);
        if (connect(clientSocket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
            close(clientSocket);
            clientSocket = -1;
            return false;
        }
        return true;
    }

    bool Disconnect() {
        if (clientSocket < 0)
            return false;
        close(clientSocket);
        clientSocket = -1;
        return true;
    }

    template<typename T>
    bool Send(const T& packet) {
        if (clientSocket < 0)
            return false;
        PacketWriter writer;
        packet.Serialize(writer);

        size_t sent = 0;
        while (sent < writer.buffer.size()) {
            ssize_t result = send(
                clientSocket,
                writer.buffer.data() + sent,
                writer.buffer.size() - sent,
                MSG_NOSIGNAL
            );
            if (result <= 0)
                return false;
            sent += result;
        }

        return true;
    }

    bool Receive() {
        if (clientSocket < 0)
            return false;
        char buffer[4096 + 1] = {};
        ssize_t receivedBytes = recv(
            clientSocket,
            buffer,
            sizeof(buffer) - 1,
            0
        );
        if (receivedBytes <= 0)
            return false;
        std::cout << "Data from server:\n";
        std::cout << std::hex;
        for (int i = 0; i < receivedBytes; i++) {
            std::cout << i << ": " << int(buffer[i]) << "\n";
        }
        receiveBuffer.push_range(std::ranges::subrange(buffer, buffer + receivedBytes));
        return true;
    }

    std::unique_ptr<BasePacket> ParseLatestPacket() {
        uint8_t packetId = receiveBuffer.front();
        receiveBuffer.pop();

        switch (packetId) {
            case 0:
                return std::make_unique<KeepAlive>()->Parse();
            case 1:
                return std::make_unique<Login>()->Parse();
            case 2:
                return std::make_unique<PreLogin>()->Parse();
            default:
                return nullptr;
        }
    }
};
