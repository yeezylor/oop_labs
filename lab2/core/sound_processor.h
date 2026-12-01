#pragma once
#include "../interfaces/audio_source.h"
#include "../interfaces/audio_sink.h"
#include "../converters/base_converter.h"

#include <memory>
#include <vector>
#include <cstddef>

class Sound_processor {
private:
    std::unique_ptr<Audio_source> source_;
    std::unique_ptr<Audio_sink> sink_;

    std::vector<std::unique_ptr<Base_converter>> converters_;

    size_t block_size_;

public:
    Sound_processor(std::unique_ptr<Audio_source> source, std::unique_ptr<Audio_sink> sink,
        std::vector<std::unique_ptr<Base_converter>> converters, size_t block_size = 4096);

    void run();
};