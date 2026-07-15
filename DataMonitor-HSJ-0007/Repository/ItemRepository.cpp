#include "ItemRepository.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "../Json/Json.h"

namespace {

Item toItem(const json::Value& value) {
    Item item;
    item.id = value.at("id").asString();
    item.name = value.at("name").asString();
    item.quantity = value.at("quantity").asInt();
    return item;
}

json::Value toJson(const Item& item) {
    json::Value value = json::Value::object();
    value.set("id", item.id);
    value.set("name", item.name);
    value.set("quantity", item.quantity);
    return value;
}

}  // namespace

ItemRepository::ItemRepository(std::string filePath) : filePath_(std::move(filePath)) { load(); }

void ItemRepository::load() {
    items_.clear();
    std::ifstream in(filePath_);
    if (!in) {
        return;  // No file yet: start with an empty dataset.
    }
    std::ostringstream buffer;
    buffer << in.rdbuf();
    std::string content = buffer.str();
    if (content.find_first_not_of(" \t\r\n") == std::string::npos) {
        return;  // Empty file.
    }
    json::Value root = json::Value::parse(content);
    for (size_t i = 0; i < root.size(); ++i) {
        items_.push_back(toItem(root.at(i)));
    }
}

void ItemRepository::save() const {
    std::filesystem::path path(filePath_);
    if (path.has_parent_path()) {
        std::filesystem::create_directories(path.parent_path());
    }
    json::Value root = json::Value::array();
    for (const auto& item : items_) {
        root.append(toJson(item));
    }
    std::ofstream out(filePath_, std::ios::trunc);
    out << root.dump();
}

void ItemRepository::reload() { load(); }

std::vector<Item> ItemRepository::findAll() const { return items_; }

std::optional<Item> ItemRepository::findById(const std::string& id) const {
    auto it = std::find_if(items_.begin(), items_.end(), [&](const Item& item) { return item.id == id; });
    if (it == items_.end()) return std::nullopt;
    return *it;
}

void ItemRepository::add(const Item& item) {
    items_.push_back(item);
    save();
}

bool ItemRepository::update(const Item& item) {
    auto it = std::find_if(items_.begin(), items_.end(),
                            [&](const Item& existing) { return existing.id == item.id; });
    if (it == items_.end()) return false;
    *it = item;
    save();
    return true;
}

bool ItemRepository::remove(const std::string& id) {
    auto it = std::find_if(items_.begin(), items_.end(), [&](const Item& item) { return item.id == id; });
    if (it == items_.end()) return false;
    items_.erase(it);
    save();
    return true;
}
