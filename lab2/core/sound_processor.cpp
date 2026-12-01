#include "sound_processor.h"
#include "../exceptions/exceptiions.h"

#include <stdexcept>
#include <utility>
#include <limits>

Sound_processor::Sound_processor(std::unique_ptr<Audio_source> source, std::unique_ptr<Audio_sink> sink,
    std::vector<std::unique_ptr<Base_converter>> converters, size_t block_size
) : source_(std::move(source)), sink_(std::move(sink)),
    converters_(std::move(converters)), block_size_(block_size)
{
    if (!source_) {
        throw Exception("Источник аудио не существует");
    }

    if (!sink_) {
        throw Exception("Приёмник аудио не существует");
    }

    if (block_size_ == 0) {
        throw Exception("Размер блока не может быть нулевым");
    }

    for (const auto& converter : converters_) {
        if (!converter) {
            throw Exception("Обнаружен пустой конвертер");
        }
    }
}

void Sound_processor::run() {
    std::vector<int16_t> buffer(block_size_);

    uint64_t start_sample = 0;

    while (true) {
        size_t count = source_->read(buffer);
        if (count == 0) {
            break;
        }
        if (count > buffer.size()) {
            throw Exception("Источник вернул некорректное количество сэмплов");
        }

        if (count > std::numeric_limits<uint64_t>::max() - start_sample) {
            throw Exception( "Переполнение позиции сэмпла");
        }

        for (auto& converter : converters_) {
            converter->convert(buffer, count, start_sample);
        }

        sink_->write(buffer, count);
        start_sample += count;
    }

    sink_->close();
}