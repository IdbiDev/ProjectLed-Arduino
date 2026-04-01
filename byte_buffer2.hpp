#pragma once
#include <cstdint>
#include <cstring>

class ByteBuffer {
public:
    static constexpr uint16_t FIXED_CAPACITY = 5000;

    ByteBuffer()
        : buffer(small), capacity(FIXED_CAPACITY), size(0), position(0) {}

    ~ByteBuffer() {
    }

    void write_uint8(uint8_t value) {
        buffer[size++] = value;
    }

    void write_uint16(uint16_t value) {
        buffer[size++] = value & 0xFF;
        buffer[size++] = (value >> 8) & 0xFF;
    }

    void write_bytes(const uint8_t* data, uint16_t length) {
        std::memcpy(buffer + size, data, length);
        size += length;
    }

    uint8_t read_uint8() {
        return (position < size) ? buffer[position++] : 0;
    }

    uint16_t read_uint16() {
        uint16_t lo = read_uint8();
        uint16_t hi = read_uint8();
        return lo | (hi << 8);
    }

    void read_bytes(uint8_t* dest, uint16_t length) {
        if (position + length <= size) {
            std::memcpy(dest, buffer + position, length);
            position += length;
        }
    }
    ByteBuffer read_bytes(uint16_t length) {
        ByteBuffer out;
        if (position + length <= size) {
            out.write_bytes(buffer + position, length);
            position += length;
        }
        return out;
    }
    void write_uint16_at(uint16_t offset, uint16_t value) {
        if (offset + 1 < size) {  // avoid out-of-bounds
            buffer[offset] = value & 0xFF;
            buffer[offset + 1] = (value >> 8) & 0xFF;
        }
    }

    uint8_t* data() const { return buffer; }
    uint16_t data_size() const { return size; }
    uint16_t remaining() const { return size - position; }

    void reset() { position = 0; }

    void clear() {
        std::memset(buffer, 0, capacity);
        size = 0;
        position = 0;
        buffer = small;
        capacity = FIXED_CAPACITY;
    }

    // Elit CSET GÍPÍT help

    uint8_t* writable_data() { return buffer + size; }
    uint16_t writable_space() const { return capacity - size; }
    void skip(uint16_t amount){
        position += amount;
    }

private:
    uint8_t small[FIXED_CAPACITY];
    uint8_t* buffer;
    uint16_t capacity;
    uint16_t size;
    uint16_t position;
};
