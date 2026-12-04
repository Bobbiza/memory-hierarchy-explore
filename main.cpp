 #include <iostream>
#include <iomanip>
#include <string>
#include <cstdio>
using namespace std;
 
// ---------- Read one key without pressing Enter ----------
#ifdef _WIN32
    #include <conio.h>
    char getKey()
    {
        return _getch();
    }
#else
    #include <termios.h>
    #include <unistd.h>
    char getKey()
    {
        termios oldSettings, newSettings;
        tcgetattr(STDIN_FILENO, &oldSettings);
        newSettings = oldSettings;
        newSettings.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
        char c = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
        return c;
    }
#endif
 
// Console colors
const string RESET = "\033[0m";
const string CYAN = "\033[36m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string RED = "\033[31m";
const string BOLD = "\033[1m";
 
// Memory information
struct Memory
{
    string name;
    string type;
    string speed;
    string accessTime;
    string capacity;
    string typicalSize;
    string cost;
    string isVolatile;
    string technology;
    string location;
    string examples;
    string description;
    string funFact;
};
 
// Memory data
Memory memories[4] =
{
    {
        "Registers",
        "CPU Internal",
        "Fastest",
        "< 1 ns (1 clock cycle)",
        "Very Small",
        "A few bytes each (32/64 bits), about 16-32 registers",
        "Very High",
        "Yes (volatile)",
        "Flip-flops built from transistors",
        "Inside the CPU core",
        "Program Counter (PC), Accumulator, Stack Pointer, Instruction Register",
        "Stores data and instructions currently needed by the CPU.",
        "The CPU can only work directly on data inside registers."
    },
    {
        "Cache",
        "High-Speed Memory",
        "Very Fast",
        "1 - 10 ns",
        "Small",
        "32 KB (L1) up to 32 MB (L3)",
        "High",
        "Yes (volatile)",
        "SRAM (Static RAM)",
        "Inside or very close to the CPU",
        "L1 (smallest, fastest), L2, L3 (largest, shared between cores)",
        "Keeps frequently accessed data close to the CPU.",
        "Cache works because programs reuse the same data (locality of reference)."
    },
    {
        "RAM",
        "Main Memory",
        "Fast",
        "50 - 100 ns",
        "Large",
        "4 GB up to 64 GB on a normal PC",
        "Medium",
        "Yes (volatile)",
        "DRAM (Dynamic RAM), e.g. DDR4 / DDR5",
        "On the motherboard (memory slots)",
        "DDR4, DDR5, laptop SO-DIMM sticks",
        "Temporarily stores running programs and active data.",
        "DRAM must be refreshed thousands of times per second or it loses data."
    },
    {
        "Secondary Storage",
        "Permanent Storage",
        "Slower",
        "SSD: ~0.1 ms | HDD: 5 - 10 ms",
        "Very Large",
        "256 GB up to several TB",
        "Low per GB",
        "No (non-volatile)",
        "Flash memory (SSD) or magnetic disks (HDD)",
        "Connected to the motherboard (SATA / NVMe)",
        "HDD, SSD, NVMe, USB flash drive",
        "Stores files and programs even when power is off.",
        "An HDD is roughly 100,000 times slower than a CPU register."
    }
};
 
// Print one line: label + value
void printLine(const string& label, const string& value)
{
    cout << YELLOW << left << setw(18) << label << RESET
         << value << endl;
}
 
// Wait for any key
void waitForKey()
{
    cout << "\nPress any key to continue...";
    getKey();
    cout << "\n";
}
 
// Display program header
void showHeader()
{
    cout << CYAN << BOLD;
    cout << "\n";
    cout << "==============================================\n";
    cout << "          MEMORY HIERARCHY EXPLORER           \n";
    cout << "==============================================\n";
    cout << RESET;
}
 
// Display main menu
void showMenu()
{
    cout << "\n";
    cout << GREEN << "--------------- MAIN MENU ----------------\n" << RESET;
    cout << "1. View Registers\n";
    cout << "2. View Cache Memory\n";
    cout << "3. View RAM\n";
    cout << "4. View Secondary Storage\n";
    cout << "5. Compare All Memory Types\n";
    cout << "0. Exit\n";
    cout << "-------------------------------------------\n";
    cout << "Press a key (0-5): ";
}
 
// Display one memory type
void showMemory(int index)
{
    Memory m = memories[index];
 
    cout << CYAN << BOLD;
    cout << "\n========== " << m.name << " ==========\n";
    cout << RESET;
 
    printLine("Type:", m.type);
    printLine("Speed:", m.speed);
    printLine("Access Time:", m.accessTime);
    printLine("Capacity:", m.capacity);
    printLine("Typical Size:", m.typicalSize);
    printLine("Cost:", m.cost);
    printLine("Volatile:", m.isVolatile);
    printLine("Technology:", m.technology);
    printLine("Location:", m.location);
    printLine("Examples:", m.examples);
    printLine("Description:", m.description);
 
    cout << GREEN << "\nDid you know? " << RESET << m.funFact << endl;
    cout << "===========================================\n";
}
 
// Compare all memory types
void compareAll()
{
    cout << CYAN << BOLD;
    cout << "\n=========================== MEMORY COMPARISON ===========================\n";
    cout << RESET;
 
    cout << left
         << setw(20) << "Memory Type"
         << setw(12) << "Speed"
         << setw(14) << "Capacity"
         << setw(14) << "Cost"
         << setw(18) << "Volatile" << endl;
 
    cout << "-------------------------------------------------------------------------\n";
 
    for (int i = 0; i < 4; i++)
    {
        cout << left
             << setw(20) << memories[i].name
             << setw(12) << memories[i].speed
             << setw(14) << memories[i].capacity
             << setw(14) << memories[i].cost
             << setw(18) << memories[i].isVolatile
             << endl;
    }
 
    cout << "-------------------------------------------------------------------------\n";
    cout << GREEN << "Fastest: Registers\n";
    cout << "Largest Capacity: Secondary Storage\n";
    cout << "Most Expensive per GB: Registers\n";
    cout << "Only Non-Volatile: Secondary Storage\n" << RESET;
    cout << "\nRule: the faster the memory, the smaller and more expensive it is.\n";
}
 
// Main function
int main()
{
    char choice;
 
    do
    {
        showHeader();
        showMenu();
 
        choice = getKey();
        cout << choice << "\n";
 
        switch (choice)
        {
            case '1':
                showMemory(0);
                waitForKey();
                break;
 
            case '2':
                showMemory(1);
                waitForKey();
                break;
 
            case '3':
                showMemory(2);
                waitForKey();
                break;
 
            case '4':
                showMemory(3);
                waitForKey();
                break;
 
            case '5':
                compareAll();
                waitForKey();
                break;
 
            case '0':
                cout << GREEN
                     << "\nThank you for using Memory Hierarchy Explorer!\n"
                     << RESET;
                break;
 
            default:
                cout << RED
                     << "\nInvalid choice! Please press 0 to 5.\n"
                     << RESET;
                waitForKey();
        }
 
    } while (choice != '0');
 
    return 0;
}
 