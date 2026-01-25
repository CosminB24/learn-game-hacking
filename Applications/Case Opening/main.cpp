#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "Case.h"
#include "CaseLoader.h"
static int caseIndexForChoice(int choice){
    switch(choice){
        case 1: return 0;
        case 2: return 1;
        case 4: return 2;
        case 5: return 3;
        case 6: return 4;
        case 7: return 5;
        default: return -1;
    }
}

static void printInventory(const std::vector<Skin>& inv){
    if(inv.empty()){
        std::cout << "Inventory is empty.\n";
        return;
    }
    std::cout << "Your items:" << "\n";
    for(size_t i=0;i<inv.size();++i){
        const auto& s = inv[i];
        std::cout << "ID " << i << ": " << s.getName() << " (" << s.getRarity() << ") price $" << s.getPrice() << "\n";
    }
}

static bool readInt(const std::string& prompt, int& value){
    if(!prompt.empty()) std::cout << prompt;
    std::string line;
    if(!std::getline(std::cin, line)){
        std::cout << "Input error.\n";
        return false;
    }
    auto begin = line.find_first_not_of(" \t\r\n");
    if(begin == std::string::npos){
        std::cout << "Invalid input. Please enter a number.\n";
        return false;
    }
    auto end = line.find_last_not_of(" \t\r\n");
    std::string trimmed = line.substr(begin, end - begin + 1);
    try{
        size_t idx = 0;
        long long v = std::stoll(trimmed, &idx);
        if(idx != trimmed.size()){
            std::cout << "Invalid input. Please enter a number.\n";
            return false;
        }
        if(v < std::numeric_limits<int>::min() || v > std::numeric_limits<int>::max()){
            std::cout << "Number out of range.\n";
            return false;
        }
        value = static_cast<int>(v);
        return true;
    } catch(...){
        std::cout << "Invalid input. Please enter a number.\n";
        return false;
    }
}

int main()
{
    double balance = 2.0;
    std::vector<Skin> inventory;
    int choice = 0;
    auto cases = CaseLoader::loadCases();

    while(choice != 11){
        std::cout<<"Your balance: $"<< balance<<"\n";
        std::cout<<"1. Revolution Case ($0.25)"<<"\n";
        std::cout<<"2. Revolution Case ($0.50)"<<"\n";
        std::cout<<"4. Revolution Case ($1.00)"<<"\n";
        std::cout<<"5. Revolution Case ($1.50)"<<"\n";
        std::cout<<"6. Revolution Case ($2.00)"<<"\n";
        std::cout<<"7. Revolution Case ($5.00)"<<"\n";
        std::cout<<"8. View Inventory"<<"\n";
        std::cout<<"9. Sell An Item"<<"\n";
        std::cout<<"10. Sell All Items"<<"\n";
        std::cout<<"11. Exit Game"<<"\n";
        if(!readInt("Enter choice: ", choice)){
            continue;
        }

        int idx = caseIndexForChoice(choice);
        if(idx >= 0){
            if(idx >= static_cast<int>(cases.size())){
                std::cout << "Case not available.\n";
                continue;
            }
            double price = cases[idx].getPrice();
            if(balance < price){
                std::cout << "Insufficient balance to open this case.\n";
                continue;
            }
            balance -= price;
            Skin drop = cases[idx].open();
            inventory.push_back(drop);
            std::cout << "You got: " << drop.getName() << " (" << drop.getRarity() << ") price $" << drop.getPrice() << "\n";
            std::cout << "Press Enter to come back..." << "\n";
            std::string _pause;
            std::getline(std::cin, _pause);
            continue;
        }

        if(choice == 8){
            printInventory(inventory);
        } else if(choice == 9){
            printInventory(inventory);
            if(inventory.empty()) continue;
            int id;
            if(!readInt("Enter ID to sell: ", id)){
                continue;
            }
            if(id < 0 || id >= static_cast<int>(inventory.size())){
                std::cout << "Invalid ID.\n";
                continue;
            }
            double p = inventory[id].getPrice();
            balance += p;
            std::cout << "Sold " << inventory[id].getName() << " for $" << p << "\n";
            inventory.erase(inventory.begin() + id);
        } else if(choice == 10){
            if(inventory.empty()){
                std::cout << "Inventory is empty.\n";
                continue;
            }
            std::cout << "Are you sure you want to sell all items? (y/n): ";
            char ans;
            std::cin >> ans;
            if(ans == 'y' || ans == 'Y'){
                double sum = 0.0;
                for(const auto& s : inventory) sum += s.getPrice();
                inventory.clear();
                balance += sum;
                std::cout << "Sold all items for $" << sum << "\n";
            } else {
                std::cout << "Cancelled.\n";
            }
        }
    }

    std::cout<<"Goodbye!"<<"\n";
    return 0;
}