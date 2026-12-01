#pragma once

#include <vector>
#include <cstdint>
#include <cstddef>

class Audio_sink {
public:
    virtual ~Audio_sink() = default;
    virtual void write(const std::vector<int16_t>& buffer, size_t count) = 0;
    virtual void close() = 0;
};