#include "converters/factory_manager.h"

#include "converters/mute_factory.h"
#include "converters/mix_factory.h"
#include "converters/noisegate_factory.h"

#include "config/config_parser.h"

#include "core/wav_source.h"
#include "core/sound_processor.h"

#include "wav/wav_writer.h"

#include "exceptions/exceptiions.h"

#include <iostream>
#include <memory>
#include <windows.h>
#include <utility>

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    if (argc != 4) {
        std::cerr<< "Некорректный запуск\n";
        return 1;
    }

    try {
        Factory_manager manager;
        manager.register_factory("mute", std::make_unique<Mute_factory>());
        manager.register_factory("mix", std::make_unique<Mix_factory>());
        manager.register_factory("noisegate",std::make_unique<Noisegate_factory>());

        Config_parser parser(manager);
        auto converters = parser.parse(argv[3]);

        auto source = std::make_unique<Wav_source>(argv[1]);
        auto sink = std::make_unique<wav_writer>(argv[2]);

        Sound_processor processor(std::move(source), std::move(sink), std::move(converters));

        processor.run();
        std::cout << "Обработка завершена успешно\n";
        return 0;
    }
    catch (const Exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
}   