/*
 * Copyright (c) 2026, Pixel Brush <pixelbrush.dev>
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 *
*/

#include "network.h"
struct Client {
    Network network;
    std::u16string username;

    void SetUsername(const std::u16string& _username) {
        username = _username;
    }

    bool Connect(int _ip, short _port) {
        return network.Connect(_ip, _port);
    }
    bool Disconnect() {
        return network.Disconnect();
    }
    void SendPreLogin() {
        PreLogin preLogin;
        preLogin.serverId_username = username;
        network.Send(preLogin);
    }

    void SendLogin() {
        Login login;
        login.entityId_protocolVersion = 14;
        login.unused_username = username;
        login.worldSeed_unused = 0;
        login.dimension_unused = 0;
        network.Send(login);
    }
};