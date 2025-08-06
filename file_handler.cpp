#include "file_handler.h"
#include <fstream>
#include <sstream>

FileHandler::FileHandler(const std::string& fname)
    : filename(fname), portfolioFilename(fname + ".portfolio") {}

std::vector<User> FileHandler::readUsers() {
    std::vector<User> users;
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string uname, hash, salt, portfolioData;

        std::getline(ss, uname, ',');
        std::getline(ss, hash, ',');
        std::getline(ss, salt, ',');
        std::getline(ss, portfolioData);

        if (!uname.empty() && !hash.empty() && !salt.empty()) {
            User user(uname, hash, salt);
            if (!portfolioData.empty()) {
                user.deserializePortfolio(portfolioData);
            }
            users.push_back(user);
        }
    }

    return users;
}

void FileHandler::writeUser(const User& user) {
    std::ofstream file(filename, std::ios::app);
    file << user.getUsername() << "," << user.getPasswordHash() << "," << user.getSalt();
    
    std::string portfolioData = user.serializePortfolio();
    if (!portfolioData.empty()) {
        file << "," << portfolioData;
    }
    file << "\n";
}

void FileHandler::updateUser(const User& user) {
    std::vector<User> users = readUsers();
    for (auto& u : users) {
        if (u.getUsername() == user.getUsername()) {
            u = user;
            break;
        }
    }
    saveAllUsers(users);
}

User* FileHandler::findUser(const std::string& username, std::vector<User>& users) {
    for (auto& user : users) {
        if (user.getUsername() == username) {
            return &user;
        }
    }
    return nullptr;
}

void FileHandler::saveAllUsers(const std::vector<User>& users) {
    std::ofstream file(filename);
    for (const auto& user : users) {
        file << user.getUsername() << "," << user.getPasswordHash() << "," << user.getSalt();
        
        std::string portfolioData = user.serializePortfolio();
        if (!portfolioData.empty()) {
            file << "," << portfolioData;
        }
        file << "\n";
    }
}
