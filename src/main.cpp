/*
 * Copyright (c) 2026, Pixel Brush <pixelbrush.dev>
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 *
*/

#include <iostream>
#include "client.h"

int main() {
    std::cout << "Started!\n";
    Client client;
    client.SetUsername(u"Player");
    if (!client.Connect(INADDR_LOOPBACK, 25565)) {
        std::cout << "Failed to connect!\n";
        return 1;
    }
    client.SendPreLogin();
    if (!client.network.Receive()) {
        std::cout << "Nothing received!\n";
        return 1;
    }
    client.SendLogin();
    std::cout << "Ended!\n";
    return 0;
}