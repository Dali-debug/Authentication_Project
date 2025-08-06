#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

// Portfolio item structure for storing user projects/achievements
struct PortfolioItem {
    std::string title;
    std::string description;
    std::string category;
    std::string date;
    
    PortfolioItem(const std::string& t, const std::string& d, const std::string& c, const std::string& dt)
        : title(t), description(d), category(c), date(dt) {}
};

class User {
private:
    std::string username;
    std::string passwordHash;
    std::string salt;
    std::string fullName;
    std::string email;
    std::string bio;
    std::vector<PortfolioItem> portfolio;

public:
    User(const std::string& uname, const std::string& pwdHash, const std::string& saltVal);
    User(const std::string& uname, const std::string& pwdHash, const std::string& saltVal,
         const std::string& name, const std::string& mail, const std::string& biography);

    // Basic authentication getters/setters
    std::string getUsername() const;
    std::string getPasswordHash() const;
    std::string getSalt() const;
    void setUsername(const std::string& uname);
    void setPasswordHash(const std::string& pwdHash);
    void setSalt(const std::string& saltVal);

    // Portfolio-specific getters/setters
    std::string getFullName() const;
    std::string getEmail() const;
    std::string getBio() const;
    void setFullName(const std::string& name);
    void setEmail(const std::string& mail);
    void setBio(const std::string& biography);

    // Portfolio management
    void addPortfolioItem(const PortfolioItem& item);
    void removePortfolioItem(const std::string& title);
    std::vector<PortfolioItem> getPortfolio() const;
    void displayPortfolio() const;
    
    // Serialization helpers
    std::string serializePortfolio() const;
    void deserializePortfolio(const std::string& data);
};

#endif
