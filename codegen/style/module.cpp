// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "codegen/style/module.h"

#include <algorithm>

namespace codegen {
namespace style {
namespace structure {
namespace {

QString fullNameKey(const FullName &name) {
	return name.join('.');
}

} // namespace

Module::Module(const QString &fullpath) : fullpath_(fullpath) {
}

void Module::addIncluded(std::shared_ptr<const Module> value) {
	const auto add = [&](const Module *module) {
		if (std::find(begin(searched_), end(searched_), module) == end(searched_)) {
			searched_.push_back(module);
		}
	};
	add(value.get());
	for (const auto module : value->searched_) {
		add(module);
	}
	included_.push_back(std::move(value));
}

bool Module::addStruct(const Struct &value) {
	if (findStruct(value.name)) {
		return false;
	}
	structsByName_.insert(fullNameKey(value.name), structs_.size());
	structs_.push_back(value);
	return true;
}

const Struct *Module::findStruct(const FullName &name) const {
	const auto key = fullNameKey(name);
	if (auto result = findStructByKey(key, *this)) {
		return result;
	}
	for (const auto module : searched_) {
		if (auto result = findStructByKey(key, *module)) {
			return result;
		}
	}
	return nullptr;
}

bool Module::addVariable(const Variable &value) {
	if (findVariable(value.name)) {
		return false;
	}
	variablesByName_.insert(fullNameKey(value.name), variables_.size());
	variables_.push_back(value);
	return true;
}

const Variable *Module::findVariable(const FullName &name, bool *outFromThisModule) const {
	const auto key = fullNameKey(name);
	if (auto result = findVariableByKey(key, *this)) {
		if (outFromThisModule) *outFromThisModule = true;
		return result;
	}
	for (const auto module : searched_) {
		if (auto result = findVariableByKey(key, *module)) {
			if (outFromThisModule) *outFromThisModule = false;
			return result;
		}
	}
	return nullptr;
}

const Struct *Module::findStructInModule(const FullName &name, const Module &module) {
	return findStructByKey(fullNameKey(name), module);
}

const Struct *Module::findStructByKey(const QString &key, const Module &module) {
	auto index = module.structsByName_.value(key, -1);
	if (index < 0) {
		return nullptr;
	}
	return &module.structs_.at(index);
}

const Variable *Module::findVariableInModule(const FullName &name, const Module &module) {
	return findVariableByKey(fullNameKey(name), module);
}

const Variable *Module::findVariableByKey(const QString &key, const Module &module) {
	auto index = module.variablesByName_.value(key, -1);
	if (index < 0) {
		return nullptr;
	}
	return &module.variables_.at(index);
}

} // namespace structure
} // namespace style
} // namespace codegen
