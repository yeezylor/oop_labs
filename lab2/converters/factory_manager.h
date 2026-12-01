#pragma once

#include "base_factory.h"

#include <string>
#include <map>
#include <memory>
#include <vector>

class Factory_manager {
private:
	std::map<std::string, std::unique_ptr<Base_factory>> factories_;
public:
	Factory_manager() = default;
	void register_factory(const std::string& name, std::unique_ptr<Base_factory> factory);
	std::unique_ptr<Base_converter> create(const std::string& name, const std::vector<std::string>& args) const;
};