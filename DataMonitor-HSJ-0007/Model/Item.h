#pragma once

#include <string>

// Generic domain record used to demonstrate file-based persistence.
// (id/name/quantity mirrors the Sample entity shape used by the main project.)
struct Item {
    std::string id;
    std::string name;
    int quantity = 0;
};
