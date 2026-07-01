#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

// Structure to hold individual account credentials
struct Account {
    std::string website;
    std::string username;
    std::string password;
};

class PasswordManager {
private:
    std::vector<Account> vault;
    const std::string masterPassword = "admin"; // Default master password

public:
    // Verify master password to grant access
    bool authenticate() {
        std::string input;
        std::cout << "\n====================================\n";
        std::cout << "  SECURE PASSWORD MANAGER SYSTEM  \n";
        std::cout << "====================================\n";
        std::cout << "Enter Master Password: ";
        std::cin >> input;

        return (input == masterPassword);
    }

    // Add a new account record
    void addPassword() {
        Account newAcc;
        std::cout << "\n--- Add New Credentials ---\n";
        std::cout << "Enter Website/Application: ";
        std::cin.ignore();
        std::getline(std::cin, newAcc.website);
        std::cout << "Enter Username/Email: ";
        std::getline(std::cin, newAcc.username);
        std::cout << "Enter Password: ";
        std::getline(std::cin, newAcc.password);

        vault.push_back(newAcc);
        std::cout << "\n[SUCCESS] Credentials saved successfully!\n";
    }

    // Display all stored accounts
    void viewPasswords() {
        if (vault.empty()) {
            std::cout << "\n[INFO] Your vault is currently empty.\n";
            return;
        }

        std::cout << "\n----------------------------------------------------------------------\n";
        std::cout << std::left << std::setw(25) << "Website"
                  << std::setw(25) << "Username"
                  << std::setw(20) << "Password" << "\n";
        std::cout << "----------------------------------------------------------------------\n";

        for (const auto& acc : vault) {
            std::cout << std::left << std::setw(25) << acc.website
                      << std::setw(25) << acc.username
                      << std::setw(20) << acc.password << "\n";
        }
        std::cout << "----------------------------------------------------------------------\n";
    }

    // Search for a specific website
    void searchPassword() {
        if (vault.empty()) {
            std::cout << "\n[INFO] Vault is empty. Nothing to search.\n";
            return;
        }

        std::string query;
        std::cout << "\nEnter Website name to search: ";
        std::cin.ignore();
        std::getline(std::cin, query);

        bool found = false;
        for (const auto& acc : vault) {
            if (acc.website == query) {
                if (!found) {
                    std::cout << "\n[MATCH FOUND]:\n";
                    std::cout << "Username: " << acc.username << "\n";
                    std::cout << "Password: " << acc.password << "\n";
                    found = true;
                }
            }
        }

        if (!found) {
            std::cout << "\n[ERROR] No credentials found for: " << query << "\n";
        }
    }
};

int main() {
    PasswordManager pm;

    // Direct authentication check before accessing the system
    if (!pm.authenticate()) {
        std::cout << "\n[ACCESS DENIED] Incorrect Master Password. Exiting...\n";
        return 1;
    }

    int choice;
    do {
        std::cout << "\n=== MAIN MENU ===\n";
        std::cout << "1. Add New Password\n";
        std::cout << "2. View All Saved Passwords\n";
        std::cout << "3. Search Password\n";
        std::cout << "4. Exit\n";
        std::cout << "Enter your choice (1-4): ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                pm.addPassword();
                break;
            case 2:
                pm.viewPasswords();
                break;
            case 3:
                pm.searchPassword();
                break;
            case 4:
                std::cout << "\nExiting Secure Vault. Stay safe!\n";
                break;
            default:
                std::cout << "\n[ERROR] Invalid choice! Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}
