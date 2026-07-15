#pragma once

#include <string>
#include <vector>

#include "../Model/Item.h"

// Read-only console rendering for the monitoring tool.
class MonitorView {
public:
    void printHeader(const std::string& timestamp) const;
    void printList(const std::vector<Item>& items) const;
    void printPrompt() const;
    void printMessage(const std::string& message) const;
};
