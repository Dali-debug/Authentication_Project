
# 🔐💼 Portfolio Authentication System in C++

## 👥 About Us

We are a team working on a secure user authentication system with integrated portfolio management using C++. The goal is to implement:
- Secure registration and login with profile management
- Portfolio project storage and management
- Password hashing and salt generation
- File-based persistent storage
- Modular code following SOLID principles

---

## 🧠 Features

### 🔐 Authentication Features
- **User Registration:** Unique usernames and strong password requirements
- **User Login:** Validates input using stored salted hashes with session management
- **Password Hashing:** Uses SHA-256 with a salt for secure storage
- **Hidden Password Input:** Cross-platform input hiding during password entry

### 💼 Portfolio Features
- **Profile Management:** Full name, email, and bio for each user
- **Portfolio Items:** Add, view, and remove projects/achievements
- **Project Categories:** Organize portfolio items by category (Web Dev, Mobile, etc.)
- **Date Tracking:** Track when projects were completed
- **Portfolio Display:** Professional portfolio view for each user

### 🗄️ Storage & Testing
- **File Storage:** User data and portfolio information stored locally
- **Data Persistence:** Portfolio data serialized with user credentials
- **Automated Testing:** GitHub Actions workflow with comprehensive test cases

---

## 🧱 Classes and Interfaces

### Core Authentication
- `UserService`: Handles registration and login with session management
- `IUserService`: Interface for user service
- `FileManager`: Handles file I/O for users and portfolio data
- `IStorage`: Interface for file storage
- `Hasher`: SHA-256 + salt password hashing
- `IHash`: Interface for hashing
- `SaltGenerator`: Generates random salts
- `ISaltGenerator`: Salt generation interface
- `PasswordValidator`: Checks password strength
- `IValidator`: Interface for input validation

### Portfolio Management
- `User`: Extended with portfolio fields (fullName, email, bio, portfolio items)
- `PortfolioItem`: Structure for storing project information
- Portfolio serialization/deserialization methods

---

## 🖼 UML Diagram

![UML Diagram](uml_auth_architecture.png)

---

## 🔁 Workflow Logic

### 🔐 Registration
1. User inputs username and password
2. Password is validated (length, chars...)
3. Optional profile information (name, email, bio)
4. Random salt is generated
5. Password + salt → hash
6. User data + profile saved to `users.txt`

### 🔑 Login
1. User inputs username and password
2. Stored salt is retrieved
3. Password + salt → hash
4. Compare with stored hash
5. Success if hashes match + user session created

### 💼 Portfolio Management
1. User must be logged in
2. Add/remove/view portfolio items
3. Update profile information
4. Data automatically saved to file system

---

## 💡 SOLID Principles

- **SRP:** Each class has a single responsibility (auth, storage, portfolio)
- **OCP:** You can extend (e.g., new hash algorithm, new portfolio fields) without modifying existing code
- **LSP:** Subclasses (e.g., Hasher, FileManager) respect expected behavior
- **ISP:** Interfaces are well-separated and role-specific
- **DIP:** `UserService` depends on abstractions (`IStorage`, `IHash`, ...)

---

## 🚀 Run Locally

```bash
# Basic build and test
make
./auth_app < test_cases.txt

# Test portfolio features
./auth_app < portfolio_test_cases.txt

# Interactive usage
./auth_app
```

---

## 💼 Portfolio Features Demo

The system now includes comprehensive portfolio management:

1. **User Registration** with optional profile information
2. **Portfolio Items** with title, description, category, and date
3. **Profile Management** to update name, email, and bio
4. **Portfolio Display** showing a professional overview
5. **Session Management** to maintain login state

Example portfolio display:
```
========== Portfolio for johndoe ==========
Name: John Doe
Email: john.doe@example.com
Bio: Software Developer passionate about creating innovative solutions

Projects & Achievements:
1. My First Web App (Web Development)
   Date: 2024-01
   Description: A full-stack e-commerce platform built with React and Node.js

2. Mobile Game Project (Game Development)
   Date: 2023-11
   Description: A 2D puzzle game developed using Unity and C#
================================================
```

---

## ⚙️ GitHub Actions Integration

The project includes a workflow that automatically:
- Installs dependencies
- Compiles the code
- Runs authentication test scenarios via `test_cases.txt`
- Tests portfolio functionality via `portfolio_test_cases.txt`

Check the [`.github/workflows/auth.yml`](.github/workflows/auth.yml) for details.

---

## 👥 Team Members
- Mohamed Ali Ben Salah
- Chahin Chaabane
- Mohamed Salah Zrigua
- Nour Mrad
- Mustapha Rekik

---

## 📂 Repository Structure

```
├── main.cpp                    # Main application with portfolio features
├── user.cpp / user.h          # User class with portfolio management
├── file_handler.cpp / .h      # File operations for users and portfolios
├── hash.cpp / .h              # Password hashing utilities
├── users.txt                  # User storage with portfolio data
├── test_cases.txt             # Basic authentication tests
├── portfolio_test_cases.txt   # Portfolio functionality tests
├── uml_auth_architecture.png  # System architecture diagram
├── README.md                  # This documentation
├── .gitignore                 # Ignore build artifacts
├── .vscode                    # IDE configuration
└── .github/
    └── workflows/
        └── auth.yml           # CI/CD pipeline
```

---

## 🎯 Use Cases

This Portfolio Authentication System is perfect for:
- **Developers** wanting to showcase their projects securely
- **Students** building a professional portfolio
- **Professionals** maintaining a record of achievements
- **Teams** sharing project information securely
- **Portfolio websites** needing backend authentication
- **Learning C++** with a real-world application example

The system demonstrates enterprise-level security practices while providing practical portfolio management features.
