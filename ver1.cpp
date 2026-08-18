#include <iostream>
#include <string>
#include <cstring>

using namespace std;

enum Role {
    ROLE_ADMIN = 0,
    ROLE_EMPLOYEE = 1,
    ROLE_CUSTOMER = 2
};

string roleToString(Role r) {
    switch (r) {
        case ROLE_ADMIN:    return "Admin";
        case ROLE_EMPLOYEE: return "Employee";
        case ROLE_CUSTOMER: return "Customer";
        default:            return "Unknown";
    }
}

struct User {
    string id;
    string username;
    string password;
    string email;
    Role   role;
    bool   active;
};

bool isValidEmail(const string& email) {
    return email.find('@') != string::npos;
}

const int MAX_USERS = 100;

struct UserModule {
    User users[MAX_USERS];
    int  userCount;
    int  nextId;

    UserModule() : userCount(0), nextId(1) {}

    int findIndexByUsername(const string& username, bool includeInactive = false) {
        for (int i = 0; i < userCount; i++) {
            if (users[i].username == username) {
                if (users[i].active || includeInactive) return i;
            }
        }
        return -1;
    }

    int findIndexById(const string& id) {
        for (int i = 0; i < userCount; i++) {
            if (users[i].id == id) return i;
        }
        return -1;
    }

    bool createAccount(const string& username, const string& password, const string& email) {
        return createAccountWithRole(username, password, email, ROLE_CUSTOMER);
    }

    bool createAccountWithRole(const string& username, const string& password,
                                const string& email, Role role) {
        if (userCount >= MAX_USERS) {
            cout << "[Error] User storage is full.\n";
            return false;
        }
        if (username.empty() || password.empty()) {
            cout << "[Error] Username/password cannot be empty.\n";
            return false;
        }
        if (!isValidEmail(email)) {
            cout << "[Error] Invalid email format: '" << email
                 << "' (must contain '@', e.g. name@example.com).\n";
            return false;
        }
        if (findIndexByUsername(username) != -1) {
            cout << "[Error] Username '" << username << "' already exists.\n";
            return false;
        }

        User u;
        u.id       = "U" + to_string(nextId++);
        u.username = username;
        u.password = password;
        u.email    = email;
        u.role     = role;
        u.active   = true;

        users[userCount++] = u;
        cout << "[OK] Account created: " << username
             << " (email: " << email
             << ", role: " << roleToString(role) << ", id: " << u.id << ")\n";
        return true;
    }

    bool login(const string& username, const string& password) {
        int idx = findIndexByUsername(username);
        if (idx == -1) {
            cout << "[Login Failed] User not found or inactive.\n";
            return false;
        }
        if (users[idx].password != password) {
            cout << "[Login Failed] Incorrect password.\n";
            return false;
        }
        cout << "[Login OK] Welcome " << users[idx].username
             << " (" << roleToString(users[idx].role) << ")\n";
        return true;
    }

    string loginGetId(const string& username, const string& password) {
        int idx = findIndexByUsername(username);
        if (idx == -1) {
            cout << "[Login Failed] User not found or inactive.\n";
            return "";
        }
        if (users[idx].password != password) {
            cout << "[Login Failed] Incorrect password.\n";
            return "";
        }
        cout << "[Login OK] Welcome " << users[idx].username
             << " (" << roleToString(users[idx].role) << ")\n";
        return users[idx].id;
    }

    bool editAccount(const string& id, const string& newUsername, const string& newPassword,
                      const string& newEmail, Role newRole) {
        int idx = findIndexById(id);
        if (idx == -1 || !users[idx].active) {
            cout << "[Error] Account id " << id << " not found.\n";
            return false;
        }

        if (!newUsername.empty() && newUsername != users[idx].username) {
            if (findIndexByUsername(newUsername) != -1) {
                cout << "[Error] Username '" << newUsername << "' already taken.\n";
                return false;
            }
            users[idx].username = newUsername;
        }
        if (!newPassword.empty()) {
            users[idx].password = newPassword;
        }
        if (!newEmail.empty()) {
            if (!isValidEmail(newEmail)) {
                cout << "[Error] Invalid email format: '" << newEmail << "'.\n";
                return false;
            }
            users[idx].email = newEmail;
        }
        users[idx].role = newRole;

        cout << "[OK] Account id " << id << " updated.\n";
        return true;
    }

    bool deleteAccount(const string& id) {
        int idx = findIndexById(id);
        if (idx == -1 || !users[idx].active) {
            cout << "[Error] Account id " << id << " not found.\n";
            return false;
        }
        users[idx].active = false;
        cout << "[OK] Account id " << id << " (" << users[idx].username << ") deleted.\n";
        return true;
    }

    void listAccounts() {
        cout << "\n--- User List ---\n";
        for (int i = 0; i < userCount; i++) {
            if (!users[i].active) continue;
            cout << "ID: " << users[i].id
                 << " | Username: " << users[i].username
                 << " | Email: " << users[i].email
                 << " | Role: " << roleToString(users[i].role) << "\n";
        }
        cout << "-----------------\n";
    }

    void printOwnInfo(const string& id) {
        int idx = findIndexById(id);
        if (idx == -1 || !users[idx].active) {
            cout << "[Error] Account id " << id << " not found.\n";
            return;
        }
        cout << "\n--- My Info ---\n";
        cout << "ID: " << users[idx].id
             << " | Username: " << users[idx].username
             << " | Email: " << users[idx].email
             << " | Role: " << roleToString(users[idx].role) << "\n";
        cout << "---------------\n";
    }

    Role getRole(const string& id) {
        int idx = findIndexById(id);
        return (idx != -1) ? users[idx].role : ROLE_CUSTOMER;
    }

    void viewInfo(const string& id) {
        int idx = findIndexById(id);
        if (idx == -1 || !users[idx].active) {
            cout << "[Error] Account id " << id << " not found.\n";
            return;
        }
        if (users[idx].role == ROLE_ADMIN) {
            listAccounts();
        } else {
            printOwnInfo(id);
        }
    }
};

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

string prompt(const string& label) {
    cout << label;
    string value;
    getline(cin, value);
    return value;
}

void pause() {
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
}

Role promptRole() {
    cout << "1. Admin\n";
    cout << "2. Employee\n";
    cout << "3. Customer\n";
    string choice = prompt("Choose a role: ");
    if (choice == "1") return ROLE_ADMIN;
    if (choice == "2") return ROLE_EMPLOYEE;
    return ROLE_CUSTOMER;
}

void handleRegister(UserModule& module) {
    cout << "\n=== Register New Account ===\n";
    string username = prompt("Username: ");
    string password = prompt("Password: ");
    string email    = prompt("Email: ");
    module.createAccount(username, password, email);
    pause();
}

void handleAdminCreateAccount(UserModule& module) {
    cout << "\n=== Create Account (Admin) ===\n";
    string username = prompt("Username: ");
    string password = prompt("Password: ");
    string email    = prompt("Email: ");
    Role role = promptRole();
    module.createAccountWithRole(username, password, email, role);
    pause();
}

void handleLoggedInMenu(UserModule& module, const string& userId) {
    bool isAdmin = (module.getRole(userId) == ROLE_ADMIN);
    bool loggedIn = true;
    while (loggedIn) {
        cout << "\n=== Account Menu ===\n";
        cout << "1. View my info\n";
        cout << "2. Edit my account\n";
        cout << "3. Delete my account\n";
        cout << "4. Logout\n";
        if (isAdmin) {
            cout << "5. Create account (choose role)\n";
        }
        string choice = prompt("Choose an option: ");

        if (choice == "1") {
            module.viewInfo(userId);
        } else if (choice == "2") {
            cout << "\n(Leave a field blank to keep it unchanged)\n";
            string newUsername = prompt("New username: ");
            string newPassword = prompt("New password: ");
            string newEmail    = prompt("New email: ");
            module.editAccount(userId, newUsername, newPassword, newEmail, ROLE_CUSTOMER);
        } else if (choice == "3") {
            string confirm = prompt("Are you sure? (y/n): ");
            if (confirm == "y" || confirm == "Y") {
                module.deleteAccount(userId);
                loggedIn = false;
            }
        } else if (choice == "4") {
            cout << "Logged out.\n";
            loggedIn = false;
        } else if (isAdmin && choice == "5") {
            handleAdminCreateAccount(module);
        } else {
            cout << "Invalid option.\n";
        }
    }
}

void handleLogin(UserModule& module) {
    const int MAX_ATTEMPTS = 3;
    for (int attempt = 1; attempt <= MAX_ATTEMPTS; attempt++) {
        cout << "\n=== Login (attempt " << attempt << "/" << MAX_ATTEMPTS << ") ===\n";
        string username = prompt("Username: ");
        string password = prompt("Password: ");

        string userId = module.loginGetId(username, password);
        if (!userId.empty()) {
            handleLoggedInMenu(module, userId);
            return;
        }

        if (attempt < MAX_ATTEMPTS) {
            cout << "Try again.\n";
        }
    }
    cout << "\nToo many failed attempts. Returning to main menu.\n";
    pause();
}

int main() {
    UserModule module;

    module.createAccountWithRole("admin", "adminPass", "admin@example.com", ROLE_ADMIN);

    clearScreen();

    bool running = true;
    while (running) {
        cout << "\n===== Welcome =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        string choice = prompt("Choose an option: ");

        if (choice == "1") {
            handleRegister(module);
        } else if (choice == "2") {
            handleLogin(module);
        } else if (choice == "3") {
            cout << "Goodbye!\n";
            running = false;
        } else {
            cout << "Invalid option, please try again.\n";
        }
    }

    return 0;
}