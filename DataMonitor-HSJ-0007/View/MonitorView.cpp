#include "MonitorView.h"

#include <iostream>

void MonitorView::printHeader(const std::string& timestamp) const {
    std::cout << "\n=== 데이터 모니터링 Tool === (조회 시각: " << timestamp << ")\n";
}

void MonitorView::printList(const std::vector<Item>& items) const {
    if (items.empty()) {
        std::cout << "(저장된 데이터 없음)\n";
        return;
    }
    std::cout << "총 " << items.size() << "건\n";
    std::cout << "ID\t이름\t수량\n";
    for (const auto& item : items) {
        std::cout << item.id << "\t" << item.name << "\t" << item.quantity << "\n";
    }
}

void MonitorView::printPrompt() const { std::cout << "[r] 새로고침  [q] 종료  선택 > "; }

void MonitorView::printMessage(const std::string& message) const { std::cout << message << "\n"; }
