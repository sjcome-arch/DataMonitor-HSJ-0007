#pragma once

#include <optional>
#include <string>
#include <vector>

#include "../Model/Item.h"

// Encapsulates CRUD access to a JSON file. Callers never see the file format;
// they only work with Item values.
class ItemRepository {
public:
    explicit ItemRepository(std::string filePath);

    std::vector<Item> findAll() const;
    std::optional<Item> findById(const std::string& id) const;

    void add(const Item& item);
    bool update(const Item& item);
    bool remove(const std::string& id);

    // Re-reads the backing file, discarding any in-memory changes.
    // Used by read-only consumers (e.g. a monitoring tool) that want the latest data.
    void reload();

private:
    std::string filePath_;
    std::vector<Item> items_;

    void load();
    void save() const;
};
