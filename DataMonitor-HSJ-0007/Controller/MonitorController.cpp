#include "MonitorController.h"

#include <chrono>
#include <ctime>
#include <iostream>
#include <sstream>

MonitorController::MonitorController(ItemRepository& repository, MonitorView& view)
    : repository_(repository), view_(view) {}

std::string MonitorController::currentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
    localtime_s(&local, &t);
    std::ostringstream out;
    out << (local.tm_year + 1900) << "-" << (local.tm_mon + 1) << "-" << local.tm_mday << " "
        << local.tm_hour << ":" << local.tm_min << ":" << local.tm_sec;
    return out.str();
}

void MonitorController::showSnapshot() {
    // Reload every time so this tool reflects whatever another process
    // (e.g. the persistence PoC or dummy data generator) just wrote to disk.
    repository_.reload();
    view_.printHeader(currentTimestamp());
    view_.printList(repository_.findAll());
}

void MonitorController::run() {
    showSnapshot();
    while (true) {
        view_.printPrompt();
        std::string input;
        std::getline(std::cin, input);
        if (input == "q" || input == "Q") {
            view_.printMessage("종료합니다.");
            break;
        }
        if (input == "r" || input == "R") {
            showSnapshot();
            continue;
        }
        view_.printMessage("잘못된 값이 입력되었습니다.");
    }
}
