/*
 * Copyright (c) 2026, Pixel Brush <pixelbrush.dev>
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 *
*/

#pragma once
#include "packet_writer.h"

class BasePacket {
public:
    uint8_t packetId;

    virtual void Serialize(PacketWriter& writer) const {
        writer.WriteDecimal<uint8_t>(packetId);
    }

    virtual ~BasePacket() = default;
};

class KeepAlive : public BasePacket {
public:
    KeepAlive() {
        packetId = 0;
    }
};

class Login : public BasePacket {
public:
    int32_t entityId_protocolVersion;
    std::u16string unused_username;
    int64_t worldSeed_unused;
    int8_t dimension_unused;

    Login() {
        packetId = 1;
    }

    void Serialize(PacketWriter& writer) const override {
        BasePacket::Serialize(writer);

        writer.WriteDecimal<int32_t>(entityId_protocolVersion);
        writer.WriteString(unused_username);
        writer.WriteDecimal<int64_t>(worldSeed_unused);
        writer.WriteDecimal<int8_t>(dimension_unused);
    }
};

class PreLogin : public BasePacket {
public:
    std::u16string serverId_username;

    PreLogin() {
        packetId = 2;
    }

    void Serialize(PacketWriter& writer) const override {
        BasePacket::Serialize(writer);

        writer.WriteString(serverId_username);
    }
};