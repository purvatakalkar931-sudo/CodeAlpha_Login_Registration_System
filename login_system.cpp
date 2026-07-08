#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

const string USER_FILE = "users.txt";

string simpleHash(const string& password) {
    string hashed = password;
    for (char& c : hashed) {
        c = c + 3; 
    }
    return hashed;
}

bool usernameExists(const string& username) {
    ifstream file(USER_FILE);
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string storedUser;
        getline(ss, storedUser, ',');
        if (storedUser == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void registerUser() {
    string username, password;
    cout << "\n--- Register ---\n";
    cout << "Enter a username: ";
    cin >> username;

    if (usernameExists(username)) {
        cout << "Username already taken. Please try again.\n";
        return;
    }

    cout << "Enter a password: ";
    cin >> password;

    ofstream file(USER_FILE, ios::app);
    if (!file) {
        cout << "Error: could not open user file.\n";
        return;
    }

    file << username << "," << simpleHash(password) << "\n";
    file.close();
    cout << "Registration successful! You can now log in.\n";
}

void loginUser() {
    string username, password;
    cout << "\n--- Login ---\n";
    cout << "Enter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;

    ifstream file(USER_FILE);
    if (!file) {
        cout << "No registered users found. Please register first.\n";
        return;
    }

    string line;
    string hashedInput = simpleHash(password);
    while (getline(file, line)) {
        stringstream ss(line);
        string storedUser, storedPass;
        getline(ss, storedUser, ',');
        getline(ss, storedPass, ',');

        if (storedUser == username) {
            if (storedPass == hashedInput) {
                cout << "Login successful! Welcome, " << username << ".\n";
            } else {
                cout << "Incorrect password.\n";
            }
            file.close();
            return;
        }
    }

    file.close();
    cout << "Username not found. Please register first.\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== Login & Registration System =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 3);

    return 0;
}
