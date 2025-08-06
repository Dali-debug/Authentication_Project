#include <iostream>
#include <random>
#include <limits>
#include "file_handler.h"
#include "hash.h"
#include "user.h"

// ===== CROSS-PLATFORM getch() =====
#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>

char getch() {
    struct termios oldt{}, newt{};
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

// Password input hidden
std::string inputHiddenPassword() {
    std::string password;
    char ch;

    while ((ch = getch()) != '\r' && ch != '\n') { // Enter key
        if (ch == '\b' || ch == 127) { // Backspace
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b";
            }
        } else {
            password.push_back(ch);
            std::cout << '*';
        }
    }
    std::cout << std::endl;
    return password;
}

// Salt generator
std::string generateSalt(size_t length = 16) {
    const std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::string salt;
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distrib(0, charset.size() - 1);

    for (size_t i = 0; i < length; ++i) {
        salt += charset[distrib(generator)];
    }

    return salt;
}

bool userExists(const std::vector<User>& users, const std::string& username) {
    for (const auto& user : users) {
        if (user.getUsername() == username) return true;
    }
    return false;
}

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void registerUser(FileHandler& handler) {
    std::string uname;
    std::cout << "=====Registration=====\n";
    std::cout << " Enter username: ";
    std::cin >> uname;

    std::vector<User> users = handler.readUsers();
    if (userExists(users, uname)) {
        std::cout << "User already exists.\n";
        return;
    }

    std::cout << " Enter password: ";
    std::string pwd = inputHiddenPassword();

    // Optional profile information
    clearInputBuffer();
    std::string fullName, email, bio;
    std::cout << " Enter full name (optional): ";
    std::getline(std::cin, fullName);
    std::cout << " Enter email (optional): ";
    std::getline(std::cin, email);
    std::cout << " Enter bio (optional): ";
    std::getline(std::cin, bio);

    std::string salt = generateSalt();
    std::string hash = Hash::sha256(pwd + salt);
    User newUser(uname, hash, salt, fullName, email, bio);
    handler.writeUser(newUser);
    std::cout << "User registered successfully.\n";
}

void loginUser(FileHandler& handler, std::string& loggedInUser) {
    std::string uname;
    std::cout << "=====Login=====\n";
    std::cout << " Enter username: ";
    std::cin >> uname;
    std::cout << " Enter password: ";
    std::string pwd = inputHiddenPassword();

    std::vector<User> users = handler.readUsers();
    for (const auto& user : users) {
        if (user.getUsername() == uname) {
            std::string hash = Hash::sha256(pwd + user.getSalt());
            if (user.getPasswordHash() == hash) {
                std::cout << "Login successful!\n";
                loggedInUser = uname;
                return;
            } else {
                std::cout << "Invalid password.\n";
                return;
            }
        }
    }

    std::cout << "User not found.\n";
}

void managePortfolio(FileHandler& handler, const std::string& username) {
    if (username.empty()) {
        std::cout << "Please login first.\n";
        return;
    }

    std::vector<User> users = handler.readUsers();
    User* currentUser = handler.findUser(username, users);
    
    if (!currentUser) {
        std::cout << "User not found.\n";
        return;
    }

    int choice;
    do {
        std::cout << "\n===== Portfolio Management =====\n";
        std::cout << "1. View Portfolio\n";
        std::cout << "2. Add Portfolio Item\n";
        std::cout << "3. Remove Portfolio Item\n";
        std::cout << "4. Update Profile\n";
        std::cout << "0. Back to Main Menu\n";
        std::cout << "Choose option: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                currentUser->displayPortfolio();
                break;
            }
            case 2: {
                clearInputBuffer();
                std::string title, description, category, date;
                std::cout << "Enter project title: ";
                std::getline(std::cin, title);
                std::cout << "Enter description: ";
                std::getline(std::cin, description);
                std::cout << "Enter category (e.g., Web Development, Mobile App, etc.): ";
                std::getline(std::cin, category);
                std::cout << "Enter date (e.g., 2024-01): ";
                std::getline(std::cin, date);
                
                currentUser->addPortfolioItem(PortfolioItem(title, description, category, date));
                handler.updateUser(*currentUser);
                std::cout << "Portfolio item added successfully!\n";
                break;
            }
            case 3: {
                clearInputBuffer();
                std::string title;
                std::cout << "Enter title of item to remove: ";
                std::getline(std::cin, title);
                currentUser->removePortfolioItem(title);
                handler.updateUser(*currentUser);
                std::cout << "Portfolio item removed (if it existed).\n";
                break;
            }
            case 4: {
                clearInputBuffer();
                std::string fullName, email, bio;
                std::cout << "Current full name: " << currentUser->getFullName() << "\n";
                std::cout << "Enter new full name (or press Enter to keep current): ";
                std::getline(std::cin, fullName);
                if (!fullName.empty()) {
                    currentUser->setFullName(fullName);
                }
                
                std::cout << "Current email: " << currentUser->getEmail() << "\n";
                std::cout << "Enter new email (or press Enter to keep current): ";
                std::getline(std::cin, email);
                if (!email.empty()) {
                    currentUser->setEmail(email);
                }
                
                std::cout << "Current bio: " << currentUser->getBio() << "\n";
                std::cout << "Enter new bio (or press Enter to keep current): ";
                std::getline(std::cin, bio);
                if (!bio.empty()) {
                    currentUser->setBio(bio);
                }
                
                handler.updateUser(*currentUser);
                std::cout << "Profile updated successfully!\n";
                break;
            }
            case 0:
                std::cout << "Returning to main menu...\n";
                break;
            default:
                std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void displayWelcomeMessage() {
    std::cout << "\n========================================\n";
    std::cout << "🚀 Welcome to Portfolio Authentication System\n";
    std::cout << "========================================\n";
    std::cout << "A secure authentication system with portfolio management\n";
    std::cout << "Build your professional portfolio while maintaining security!\n";
    std::cout << "========================================\n";
}

int main() {
    FileHandler handler("users.txt");
    std::string loggedInUser = "";

    displayWelcomeMessage();

    int choice;
    do {
        std::cout << "\n===== Main Menu =====\n";
        std::cout << "1. Register\n";
        std::cout << "2. Login\n";
        std::cout << "3. Manage Portfolio" << (loggedInUser.empty() ? " (Login Required)" : " [" + loggedInUser + "]") << "\n";
        std::cout << "4. Logout\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose option: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                registerUser(handler);
                break;
            case 2:
                loginUser(handler, loggedInUser);
                break;
            case 3:
                managePortfolio(handler, loggedInUser);
                break;
            case 4:
                if (!loggedInUser.empty()) {
                    std::cout << "Logged out successfully.\n";
                    loggedInUser = "";
                } else {
                    std::cout << "You are not logged in.\n";
                }
                break;
            case 0:
                std::cout << "Exiting... Thank you for using Portfolio Authentication System!\n";
                break;
            default:
                std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
