/*
 * Copyright (c) 2026, Pixel Brush <pixelbrush.dev>
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 *
*/

#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <type_traits>
#include <limits>
#include <stdexcept>

class PacketWriter {
public:
    std::vector<uint8_t> buffer;

    template<typename T>
    void WriteDecimal(T _value) {
        static_assert(std::is_integral_v<T>);

        using U = std::make_unsigned_t<T>;
        U v = static_cast<U>(_value);

        for (int i = sizeof(T) - 1; i >= 0; --i) {
            buffer.push_back(
                static_cast<uint8_t>(v >> (i * 8))
            );
        }
    }

    void WriteString(const std::u16string& _value) {
        if (_value.size() > UINT16_MAX)
            throw std::length_error("String too long");

        WriteDecimal<uint16_t>(static_cast<uint16_t>(_value.size()));

        for (char16_t c : _value)
            WriteDecimal<uint16_t>(c);
    }
};