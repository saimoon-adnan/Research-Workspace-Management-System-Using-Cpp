#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ==================== USER CLASS ====================
class User {
public:
    int id;
    string username;
    string password;
    string role;        // "student" or "supervisor"
    string email;
    int failedAttempts = 0;
    bool isLocked = false;

    User(int _id, string _user, string _pass, string _role, string _email)
        : id(_id), username(_user), password(_pass), role(_role), email(_email) {}
};

// ==================== MAIN SYSTEM ====================
class ResoriumSystem {
private:
    vector<User> users;
    User* currentUser = nullptr;
    int nextUserId = 3;  // 1 and 2 already seeded

public:
    ResoriumSystem() {
        // Demo Users
        users.emplace_back(1, "student1", "123", "student", "student1@email.com");
        users.emplace_back(2, "sup1", "123", "supervisor", "sup1@email.com");
    }

    // ==================== REGISTER ====================
    void registerUser() {
        string username, password, role, email;

        cout << "\n=== RESORIUM Registration ===\n";
        cout << "Enter Username: ";
        cin >> username;

        // Check if username already exists
        for (const auto& u : users) {
            if (u.username == username) {
                cout << " Username already taken!\n";
                return;
            }
        }

        cout << "Enter Password: ";
        cin >> password;
        cout << "Enter Email: ";
        cin >> email;
        cout << "Select Role (student/supervisor): ";
        cin >> role;

        if (role != "student" && role != "supervisor") {
            cout << "Invalid role! Only 'student' or 'supervisor' allowed.\n";
            return;
        }

        users.emplace_back(nextUserId++, username, password, role, email);
        cout << "Registration Successful! Your ID is " << nextUserId-1 << endl;
    }

    // ==================== LOGIN ====================
    bool login() {
        string username, password;
        const int MAX_ATTEMPTS = 3;

        cout << "\n=== RESORIUM Login ===\n";
        cout << "Username: ";
        cin >> username;

        // Find user
        User* foundUser = nullptr;
        for (auto& user : users) {
            if (user.username == username) {
                foundUser = &user;
                break;
            }
        }

        if (!foundUser) {
            cout << "Username not found!\n";
            return false;
        }

        // Password attempts
        while (foundUser->failedAttempts < MAX_ATTEMPTS) {
            cout << "Password: ";
            cin >> password;

            if (foundUser->isLocked) {
                cout << "Your account is locked!\n";
                return false;
            }

            if (foundUser->password == password) {
                currentUser = foundUser;
                foundUser->failedAttempts = 0;
                cout << "\nLogin Successful! Welcome, " << foundUser->username 
                     << " (" << foundUser->role << ")\n";
                return true;
            } else {
                foundUser->failedAttempts++;
                cout << "Wrong Password! Attempts left: " 
                     << (MAX_ATTEMPTS - foundUser->failedAttempts) << endl;

                if (foundUser->failedAttempts >= MAX_ATTEMPTS) {
                    foundUser->isLocked = true;
                    cout << "Account has been locked due to too many failed attempts!\n";
                    return false;
                }
            }
        }
        return false;
    }

    // ==================== DASHBOARD ====================
    void showDashboard() {
        if (!currentUser) return;

        bool running = true;
        while (running) {
            cout << "\n============================================\n";
            cout << "          RESORIUM DASHBOARD\n";
            cout << "============================================\n";
            cout << "Welcome, " << currentUser->username 
                 << " (" << currentUser->role << ")\n\n";

            cout << "1. My Projects\n";
            cout << "2. Documents\n";
            cout << "3. Code Repository\n";
            cout << "4. Research Papers\n";
            cout << "5. Tasks\n";
            cout << "6. Profile\n";
            if (currentUser->role == "supervisor") {
                cout << "7. Supervisor Module\n";
            }
            cout << "0. Logout\n";
            cout << "============================================\n";
            cout << "Enter your choice: ";

            int choice;
            cin >> choice;

            switch (choice) {
                case 1: cout << "\n[My Projects - Under Development]\n"; break;
                case 2: cout << "\n[Documents Module - Under Development]\n"; break;
                case 3: cout << "\n[Code Repository - Under Development]\n"; break;
                case 4: cout << "\n[Research Papers - Under Development]\n"; break;
                case 5: cout << "\n[Tasks Module - Under Development]\n"; break;
                case 6: cout << "\n[Profile - Under Development]\n"; break;
                case 7:
                    if (currentUser->role == "supervisor")
                        cout << "\n[ Supervisor Module - Under Development]\n";
                    else
                        cout << "Access Denied!\n";
                    break;
                case 0:
                    cout << "\nLogging out...\n";
                    currentUser = nullptr;
                    running = false;
                    break;
                default:
                    cout << "Invalid option!\n";
            }
        }
    }
};

// ==================== MAIN ====================
int main() {
    ResoriumSystem system;
    bool exitProgram = false;

    cout << "Welcome to RESORIUM - Your Research Workspace Management System\n";

    while (!exitProgram) {
        cout << "\n================ MAIN MENU ================\n";
        cout << "1. Login\n";
        cout << "2. Register New Account\n";
        cout << "3. Exit\n";
        cout << "==========================================\n";
        cout << "Enter choice: ";

        int mainChoice;
        cin >> mainChoice;

        if (mainChoice == 1) {
            if (system.login()) {
                system.showDashboard();
            }
        } else if (mainChoice == 2) {
            system.registerUser();
        } else if (mainChoice == 3) {
            exitProgram = true;
        } else {
            cout << "Invalid choice!\n";
        }
    }

    cout << "\nThank you for using RESORIUM!\n";
    return 0;
}