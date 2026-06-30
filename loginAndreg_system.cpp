#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

const string USER_FILE = "users.txt";

bool isValidUsername(const string &username) {
    if (username.length() < 4 || username.length() > 20) return false;
    for (char c : username) {
        if (!isalnum(c) && c != '_') return false;
    }
    return true;
}

bool isValidPassword(const string &password) {
    if (password.length() < 6) return false;
    for (char c : password) {
        if (isspace(c)) return false;
    }
    return true;
}

bool usernameExists(const string &username) {
    ifstream file(USER_FILE);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string storedUser;
        getline(ss, storedUser, ':');
        if (storedUser == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void registerUser(const string &username, const string &password) {
    if (!isValidUsername(username)) {
        cout << "Registration failed: username must be 4-20 characters, letters, digits or underscore only." << endl;
        return;
    }
    if (!isValidPassword(password)) {
        cout << "Registration failed: password must be at least 6 characters with no spaces." << endl;
        return;
    }
    if (usernameExists(username)) {
        cout << "Registration failed: username already exists." << endl;
        return;
    }

    ofstream file(USER_FILE, ios::app);
    if (!file.is_open()) {
        cout << "Registration failed: could not access user database." << endl;
        return;
    }
    file << username << ":" << password << endl;
    file.close();
    cout << "Registration successful. You can now log in." << endl;
}

void loginUser(const string &username, const string &password) {
    ifstream file(USER_FILE);
    if (!file.is_open()) {
        cout << "Login failed: no users registered yet." << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string storedUser, storedPassword;
        getline(ss, storedUser, ':');
        getline(ss, storedPassword, ':');
        if (storedUser == username) {
            file.close();
            if (storedPassword == password) {
                cout << "Login successful. Welcome, " << username << "!" << endl;
            } else {
                cout << "Login failed: incorrect password." << endl;
            }
            return;
        }
    }
    file.close();
    cout << "Login failed: username not found." << endl;
}

int main() {
    int choice;
    string username, password;

    while (true) {
        cout << "\n--- Login & Registration System ---" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;
            registerUser(username, password);
        } else if (choice == 2) {
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;
            loginUser(username, password);
        } else if (choice == 3) {
            cout << "Goodbye!" << endl;
            break;
        } else {
            cout << "Invalid choice, try again." << endl;
        }
    }

    return 0;
}