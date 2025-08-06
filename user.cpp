#include "user.h"
#include <iostream>
#include <sstream>

User::User(const std::string& uname, const std::string& pwdHash, const std::string& saltVal)
    : username(uname), passwordHash(pwdHash), salt(saltVal), fullName(""), email(""), bio("") {}

User::User(const std::string& uname, const std::string& pwdHash, const std::string& saltVal,
           const std::string& name, const std::string& mail, const std::string& biography)
    : username(uname), passwordHash(pwdHash), salt(saltVal), fullName(name), email(mail), bio(biography) {}

// Basic authentication methods
std::string User::getUsername() const {
    return username;
}

std::string User::getPasswordHash() const {
    return passwordHash;
}

std::string User::getSalt() const {
    return salt;
}

void User::setUsername(const std::string& uname) {
    username = uname;
}

void User::setPasswordHash(const std::string& pwdHash) {
    passwordHash = pwdHash;
}

void User::setSalt(const std::string& saltVal) {
    salt = saltVal;
}

// Portfolio-specific methods
std::string User::getFullName() const {
    return fullName;
}

std::string User::getEmail() const {
    return email;
}

std::string User::getBio() const {
    return bio;
}

void User::setFullName(const std::string& name) {
    fullName = name;
}

void User::setEmail(const std::string& mail) {
    email = mail;
}

void User::setBio(const std::string& biography) {
    bio = biography;
}

void User::addPortfolioItem(const PortfolioItem& item) {
    portfolio.push_back(item);
}

void User::removePortfolioItem(const std::string& title) {
    for (auto it = portfolio.begin(); it != portfolio.end(); ++it) {
        if (it->title == title) {
            portfolio.erase(it);
            break;
        }
    }
}

std::vector<PortfolioItem> User::getPortfolio() const {
    return portfolio;
}

void User::displayPortfolio() const {
    std::cout << "\n========== Portfolio for " << username << " ==========\n";
    if (!fullName.empty()) std::cout << "Name: " << fullName << "\n";
    if (!email.empty()) std::cout << "Email: " << email << "\n";
    if (!bio.empty()) std::cout << "Bio: " << bio << "\n";
    
    if (portfolio.empty()) {
        std::cout << "No portfolio items yet.\n";
    } else {
        std::cout << "\nProjects & Achievements:\n";
        for (size_t i = 0; i < portfolio.size(); ++i) {
            const auto& item = portfolio[i];
            std::cout << (i + 1) << ". " << item.title << " (" << item.category << ")\n";
            std::cout << "   Date: " << item.date << "\n";
            std::cout << "   Description: " << item.description << "\n\n";
        }
    }
    std::cout << "================================================\n";
}

std::string User::serializePortfolio() const {
    std::stringstream ss;
    ss << fullName << "|" << email << "|" << bio << "|";
    for (const auto& item : portfolio) {
        ss << item.title << ";" << item.description << ";" << item.category << ";" << item.date << ",";
    }
    return ss.str();
}

void User::deserializePortfolio(const std::string& data) {
    if (data.empty()) return;
    
    std::stringstream ss(data);
    std::string token;
    
    // Parse profile info
    std::getline(ss, fullName, '|');
    std::getline(ss, email, '|');
    std::getline(ss, bio, '|');
    
    // Parse portfolio items
    std::string portfolioData;
    std::getline(ss, portfolioData);
    
    if (!portfolioData.empty()) {
        std::stringstream portfolioStream(portfolioData);
        std::string itemData;
        
        while (std::getline(portfolioStream, itemData, ',')) {
            if (itemData.empty()) continue;
            
            std::stringstream itemStream(itemData);
            std::string title, description, category, date;
            
            std::getline(itemStream, title, ';');
            std::getline(itemStream, description, ';');
            std::getline(itemStream, category, ';');
            std::getline(itemStream, date, ';');
            
            if (!title.empty()) {
                portfolio.emplace_back(title, description, category, date);
            }
        }
    }
}
