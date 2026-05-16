/*
 * InventoryManager.cpp  –  C++ layer of the Hybrid Inventory Manager
 *
 * Wraps the C backend (inventory.c) in a class.
 * Uses std::vector and std::sort as required by the spec.
 */

#include "InventoryManager.h"
#include "inventory.h"

#include <algorithm>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <vector>

/* ------------------------------------------------------------------ */
/* ANSI colour helpers (optional but improves readability)             */
/* ------------------------------------------------------------------ */
namespace {
    constexpr const char *RESET  = "\033[0m";
    constexpr const char *BOLD   = "\033[1m";
    constexpr const char *GREEN  = "\033[32m";
    constexpr const char *YELLOW = "\033[33m";
    constexpr const char *CYAN   = "\033[36m";
    constexpr const char *RED    = "\033[31m";
}

/* ------------------------------------------------------------------ */
/* InventoryManager public interface                                   */
/* ------------------------------------------------------------------ */

bool InventoryManager::addItem(int id, const std::string &name,
                                int qty, float price)
{
    Item item{};
    item.id         = id;
    item.quantity   = qty;
    item.price      = price;
    item.is_deleted = 0;

    /* name truncation guard */
    std::strncpy(item.name, name.c_str(), MAX_NAME_LEN - 1);
    item.name[MAX_NAME_LEN - 1] = '\0';

    if (add_item(item)) {
        std::cout << GREEN << "[OK] Item " << id << " added.\n" << RESET;
        return true;
    }
    std::cout << RED << "[FAIL] Could not add item (duplicate ID or file error).\n" << RESET;
    return false;
}

bool InventoryManager::viewItem(int id)
{
    Item out{};
    if (get_item(id, &out)) {
        printHeader();
        printRow(out);
        return true;
    }
    std::cout << RED << "[FAIL] Item " << id << " not found or has been deleted.\n" << RESET;
    return false;
}

bool InventoryManager::updateItem(int id, const std::string &name,
                                   int qty, float price)
{
    Item updated{};
    updated.id         = id;
    updated.quantity   = qty;
    updated.price      = price;
    updated.is_deleted = 0;

    std::strncpy(updated.name, name.c_str(), MAX_NAME_LEN - 1);
    updated.name[MAX_NAME_LEN - 1] = '\0';

    if (update_item(id, &updated)) {
        std::cout << GREEN << "[OK] Item " << id << " updated.\n" << RESET;
        return true;
    }
    std::cout << RED << "[FAIL] Item " << id << " not found or already deleted.\n" << RESET;
    return false;
}

bool InventoryManager::deleteItem(int id)
{
    if (delete_item(id)) {
        std::cout << GREEN << "[OK] Item " << id << " deleted.\n" << RESET;
        return true;
    }
    std::cout << RED << "[FAIL] Item " << id << " not found or already deleted.\n" << RESET;
    return false;
}

void InventoryManager::listAll(SortMode mode)
{
    /* STL requirement #1: std::vector to hold items from C layer */
    static constexpr int MAX_BUF = 1024;
    std::vector<Item> items(MAX_BUF);

    int n = list_items(items.data(), MAX_BUF);
    items.resize(static_cast<std::size_t>(n));

    if (items.empty()) {
        std::cout << YELLOW << "(No active items in inventory.)\n" << RESET;
        return;
    }

    /* STL requirement #2: std::sort  */
    if (mode == SortMode::ByName) {
        std::sort(items.begin(), items.end(),
                  [](const Item &a, const Item &b) {
                      return std::strcmp(a.name, b.name) < 0;
                  });
    } else {
        std::sort(items.begin(), items.end(),
                  [](const Item &a, const Item &b) {
                      return a.id < b.id;
                  });
    }

    printHeader();
    for (const auto &item : items)
        printRow(item);

    std::cout << BOLD << "\n  Total active items: " << n << "\n" << RESET;
}

/* ------------------------------------------------------------------ */
/* Private formatting helpers                                          */
/* ------------------------------------------------------------------ */

void InventoryManager::printHeader() const
{
    std::cout << BOLD << CYAN;
    std::cout << "\n  " << std::left
              << std::setw(6)  << "ID"
              << std::setw(42) << "Name"
              << std::setw(12) << "Qty"
              << "Price\n";
    std::cout << "  " << std::string(70, '-') << "\n" << RESET;
}

void InventoryManager::printRow(const Item &item) const
{
    std::cout << "  "
              << std::left  << std::setw(6)  << item.id
              << std::left  << std::setw(42) << item.name
              << std::left  << std::setw(12) << item.quantity
              << std::fixed << std::setprecision(2) << item.price
              << "\n";
}
