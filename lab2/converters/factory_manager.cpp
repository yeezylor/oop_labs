#include "factory_manager.h"
#include "../exceptions/exceptiions.h"

#include <stdexcept>
#include <string>

void Factory_manager::register_factory(const std::string& name, std::unique_ptr<Base_factory> factory) {
	if (name.empty()) {
		throw Exception(std::string("Имя фабрики пустое"));
	}
	if (!factory) {
		throw Exception(std::string("Фабрика не существует"));
	}

	if (factories_.count(name) > 0) {
		throw Exception( "Фабрика уже зарегистрирована: " + name);
	}

	factories_.try_emplace(name, std::move(factory));
}

std::unique_ptr<Base_converter> Factory_manager::create(const std::string& name, const std::vector<std::string>& args) const {
	auto found_factory = factories_.find(name);
	if (found_factory == factories_.end()) {
		throw Exception(std::string("Конвертер не найден"));
	}
	return found_factory->second->create(args);
}