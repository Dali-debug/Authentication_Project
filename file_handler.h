#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "user.h"
#include <vector>
#include <string>

class FileHandler {
private:
    std::string filename;
    std::string portfolioFilename;

public:
    FileHandler(const std::string& fname);

    std::vector<User> readUsers();
    void writeUser(const User& user);
    void updateUser(const User& user);
    User* findUser(const std::string& username, std::vector<User>& users);
    void saveAllUsers(const std::vector<User>& users);
};

#endif
