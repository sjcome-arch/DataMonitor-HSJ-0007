#pragma once

#include "../Repository/ItemRepository.h"
#include "../View/MonitorView.h"

// Drives the read-only monitoring loop: reload the backing file, render it,
// then wait for the user to refresh again or quit. Never mutates data.
class MonitorController {
public:
    MonitorController(ItemRepository& repository, MonitorView& view);

    void run();

private:
    ItemRepository& repository_;
    MonitorView& view_;

    std::string currentTimestamp() const;
    void showSnapshot();
};
