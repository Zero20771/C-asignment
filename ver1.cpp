#include <iostream>
#include <string>
#include <cstring>
#include <vector>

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

enum Action {
    ACTION_VIEW_ALL = 0,
    ACTION_CREATE_FOR_OTHERS = 1,
    ACTION_EDIT_OTHERS = 2,
    ACTION_DELETE_OTHERS = 3,
    ACTION_COUNT = 4
};

const int ROLE_COUNT = 3;

bool permissionMatrix[ROLE_COUNT][ACTION_COUNT] = {
    {  true,    true,            true,       true  },
    {  true,    false,           false,      false },
    {  false,   false,           false,      false }
};

bool hasPermission(Role role, Action action) {
    return permissionMatrix[role][action];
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
    vector<User> users;
    int          nextId;

    UserModule() : nextId(1) {}

    int findIndexByUsername(const string& username, bool includeInactive = false) {
        for (size_t i = 0; i < users.size(); i++) {
            if (users[i].username == username) {
                if (users[i].active || includeInactive) return static_cast<int>(i);
            }
        }
        return -1;
    }

    int findIndexById(const string& id) {
        for (size_t i = 0; i < users.size(); i++) {
            if (users[i].id == id) return static_cast<int>(i);
        }
        return -1;
    }

    bool createAccount(const string& username, const string& password, const string& email) {
        return createAccountWithRole(username, password, email, ROLE_CUSTOMER);
    }

    bool createAccountWithRole(const string& username, const string& password,
                                const string& email, Role role) {
        if (static_cast<int>(users.size()) >= MAX_USERS) {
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

        users.push_back(u);
        cout << "[OK] Account created: " << username
             << " (email: " << email
             << ", role: " << roleToString(role) << ", id: " << u.id << ")\n";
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


    bool editOwnAccount(const string& id, const string& newUsername, const string& newPassword,
                         const string& newEmail) {
        int idx = findIndexById(id);
        if (idx == -1 || !users[idx].active) {
            cout << "[Error] Account id " << id << " not found.\n";
            return false;
        }
        Role lockedRole = users[idx].role; // role cannot change via self-edit
        return editAccount(id, newUsername, newPassword, newEmail, lockedRole);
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
        for (size_t i = 0; i < users.size(); i++) {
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
        if (hasPermission(users[idx].role, ACTION_VIEW_ALL)) {
            listAccounts();
        } else {
            printOwnInfo(id);
        }
    }
};

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

void printBanner() {
    cout << R"(
888   |      e      ,d88~~\ 888~~\  888 888b    |       888   |            d8             888 
888___|     d8b     8888    888   | 888 |Y88b   |       888___|  e88~-_  _d88__  e88~~8e  888 
888   |    /Y88b    `Y88b   888 _/  888 | Y88b  |       888   | d888   i  888   d888  88b 888 
888   |   /  Y88b    `Y88b, 888  \  888 |  Y88b |       888   | 8888   |  888   8888__888 888 
888   |  /____Y88b     8888 888   | 888 |   Y88b|       888   | Y888   '  888   Y888    , 888 
888   | /      Y88b \__88P' 888__/  888 |    Y888       888   |  "88_-~   "88_/  "88___/  888 
)" << endl;
}

string prompt(const string& label) {
    cout << label;
    string value;
    getline(cin, value);
    if (!cin) {
        cout << "\n[Input closed] Exiting.\n";
        exit(0);
    }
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

void handleEditOtherAccount(UserModule& module) {
    cout << "\n=== Edit Another Account ===\n";
    module.listAccounts();
    string targetId = prompt("Enter the ID of the account to edit: ");
    cout << "(Leave a field blank to keep it unchanged)\n";
    string newUsername = prompt("New username: ");
    string newPassword = prompt("New password: ");
    string newEmail    = prompt("New email: ");
    cout << "New role:\n";
    Role newRole = promptRole();
    module.editAccount(targetId, newUsername, newPassword, newEmail, newRole);
    pause();
}

void handleDeleteOtherAccount(UserModule& module) {
    cout << "\n=== Delete Another Account ===\n";
    module.listAccounts();
    string targetId = prompt("Enter the ID of the account to delete: ");
    string confirm = prompt("Are you sure? (y/n): ");
    if (confirm == "y" || confirm == "Y") {
        module.deleteAccount(targetId);
    }
    pause();
}


void handleLoggedInMenu(UserModule& module, const string& userId) {
    Role callerRole = module.getRole(userId);
    bool canViewAll      = hasPermission(callerRole, ACTION_VIEW_ALL);
    bool canCreateOthers = hasPermission(callerRole, ACTION_CREATE_FOR_OTHERS);
    bool canEditOthers   = hasPermission(callerRole, ACTION_EDIT_OTHERS);
    bool canDeleteOthers = hasPermission(callerRole, ACTION_DELETE_OTHERS);

    bool loggedIn = true;
    while (loggedIn) {
        cout << "\n=== Account Menu ===\n";
        cout << (canViewAll ? "1. View all User Info\n" : "1. View my info\n");
        cout << "2. Edit my account\n";
        cout << "3. Delete my account\n";
        cout << "4. Logout\n";
        if (canCreateOthers) cout << "5. Create account (choose role)\n";
        if (canEditOthers)   cout << "6. Edit another account\n";
        if (canDeleteOthers) cout << "7. Delete another account\n";

        string choice = prompt("Choose an option: ");

        if (choice == "1") {
            module.viewInfo(userId);
        } else if (choice == "2") {
            cout << "\n(Leave a field blank to keep it unchanged)\n";
            string newUsername = prompt("New username: ");
            string newPassword = prompt("New password: ");
            string newEmail    = prompt("New email: ");
            module.editOwnAccount(userId, newUsername, newPassword, newEmail);
        } else if (choice == "3") {
            string confirm = prompt("Are you sure? (y/n): ");
            if (confirm == "y" || confirm == "Y") {
                module.deleteAccount(userId);
                loggedIn = false;
            }
        } else if (choice == "4") {
            cout << "Logged out.\n";
            loggedIn = false;
        } else if (canCreateOthers && choice == "5") {
            handleAdminCreateAccount(module);
        } else if (canEditOthers && choice == "6") {
            handleEditOtherAccount(module);
        } else if (canDeleteOthers && choice == "7") {
            handleDeleteOtherAccount(module);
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
    printBanner();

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
