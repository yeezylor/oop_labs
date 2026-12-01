#pragma once

#include "../converters/factory_manager.h"
#include "../converters/base_converter.h"

#include <string>
#include <vector>
#include <memory>

class Config_parser {
private:
    Factory_manager& factory_manager_;

public:
    explicit Config_parser(Factory_manager& manager);
    std::vector<std::unique_ptr<Base_converter>> parse(const std::string& config_path) const;
};