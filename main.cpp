/*
 * main.cpp  –  Console menu for the Hybrid Inventory Manager
 */

#include "InventoryManager.h"

#include <iostream>
#include <limits>
#include <string>

/* ------------------------------------------------------------------ */
/* ANSI colours                                                        */
/* ------------------------------------------------------------------ */
namespace {
    constexpr const char *RESET  = "\033[0m";
    constexpr const char *BOLD   = "\033[1m";
    constexpr const char *CYAN   = "\033[36m";
    constexpr const char *YELLOW = "\033[33m";
    constexpr const char *RED    = "\033[31m";
}

/* ------------------------------------------------------------------ */
/* Validated input helpers                                             */
/* ------------------------------------------------------------------ */

/* Read a positive integer (id); re-prompts on bad input. */
static int readPositiveInt(const std::string &prompt)
{
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "  [!] Must be a positive integer. Try again.\n" << RESET;
    }
}

/* Read an integer >= 0 (quantity). */
static int readNonNegInt(const std::string &prompt)
{
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "  [!] Must be >= 0. Try again.\n" << RESET;
    }
}

/* Read a float >= 0 (price). */
static float readNonNegFloat(const std::string &prompt)
{
    float v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v >= 0.0f) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "  [!] Must be >= 0. Try again.\n" << RESET;
    }
}

/* Read a non-empty string (name). */
static std::string readName(const std::string &prompt)
{
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty())
            return s;
        std::cout << RED << "  [!] Name must not be empty. Try again.\n" << RESET;
    }
}

/* ------------------------------------------------------------------ */
/* Menu actions                                                        */
/* ------------------------------------------------------------------ */

static void doAdd(InventoryManager &mgr)
{
    std::cout << BOLD << "\n--- Add Item ---\n" << RESET;
    int         id  = readPositiveInt  ("  ID       : ");
    std::string nm  = readName         ("  Name     : ");
    int         qty = readNonNegInt    ("  Quantity : ");
    float       pr  = readNonNegFloat  ("  Price    : ");
    mgr.addItem(id, nm, qty, pr);
}

static void doView(InventoryManager &mgr)
{
    std::cout << BOLD << "\n--- View Item ---\n" << RESET;
    int id = readPositiveInt("  ID : ");
    mgr.viewItem(id);
}

static void doUpdate(InventoryManager &mgr)
{
    std::cout << BOLD << "\n--- Update Item ---\n" << RESET;
    int         id  = readPositiveInt ("  ID (to update) : ");
    std::string nm  = readName        ("  New Name       : ");
    int         qty = readNonNegInt   ("  New Quantity   : ");
    float       pr  = readNonNegFloat ("  New Price      : ");
    mgr.updateItem(id, nm, qty, pr);
}

static void doDelete(InventoryManager &mgr)
{
    std::cout << BOLD << "\n--- Delete Item ---\n" << RESET;
    int id = readPositiveInt("  ID : ");
    mgr.deleteItem(id);
}

static void doList(InventoryManager &mgr)
{
    std::cout << BOLD << "\n--- List All Items ---\n" << RESET;
    std::cout << "  Sort by: (1) ID  (2) Name  [default=1]: ";
    int ch = 1;
    if (std::cin >> ch) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    } else {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        ch = 1;
    }

    InventoryManager::SortMode mode =
        (ch == 2) ? InventoryManager::SortMode::ByName
                  : InventoryManager::SortMode::ById;
    mgr.listAll(mode);
}

/* ------------------------------------------------------------------ */
/* Main menu loop                                                      */
/* ------------------------------------------------------------------ */

static void printMenu()
{
    std::cout << BOLD << CYAN
              << "\n╔══════════════════════════════╗\n"
              << "║    HYBRID INVENTORY MANAGER  ║\n"
              << "╠══════════════════════════════╣\n" << RESET
              << CYAN
              << "║  1. Add item                 ║\n"
              << "║  2. View item                ║\n"
              << "║  3. Update item              ║\n"
              << "║  4. Delete item              ║\n"
              << "║  5. List all items           ║\n"
              << "║  6. Exit                     ║\n"
              << "╚══════════════════════════════╝\n" << RESET
              << YELLOW << "  Choice: " << RESET;
}

int main()
{
    InventoryManager mgr;

    while (true) {
        printMenu();

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << RED << "  [!] Invalid input.\n" << RESET;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1: doAdd(mgr);    break;
        case 2: doView(mgr);   break;
        case 3: doUpdate(mgr); break;
        case 4: doDelete(mgr); break;
        case 5: doList(mgr);   break;
        case 6:
            std::cout << BOLD << "\nGoodbye!\n" << RESET;
            return 0;
        default:
            std::cout << RED << "  [!] Please enter 1-6.\n" << RESET;
        }
    }
}
