#include <iostream>
using namespace std;

struct User {
    string username;
    string password;
    vector<string> permissions; // Authorization role:"admin", "editor", "viewer"; changed to vector for fine-grained control
    User* next;

    User(const string& u, const string& p, const vector<string>& prms = {"viewer"})
    {
        username = u;
        password = p;
        permissions = prms;
        next = nullptr;
    }
};

bool insertUser(User*& head, const string& username, const string& password, const string& role = "viewer") {
   
    // The User constructor returns the default role if none is specified to insertUser.
    User* newUser = new User(username, password, role);
    newUser->next = head;
    head = newUser;

    return true;
}

// * Prototype: User* findUser(User* head, const string& username);

bool authorize(User* head, const string& username, const string& action) {

    // Find the user
    User* user = findUser(head, username);

    // If the user doesn't exist, return false.
    if (user == nullptr) {
        return false;
    }

    // Get the authenticated user's role
    const string& role = user->role;

    //  Check authorization based on the user's role: "admin" return true for access to eveythin
    if (role == "admin") {

        return true;
    }
    // "editor" allowed actions: "view", "edit", "create"
    else if (role == "editor") {

        if (action == "view" || action == "edit" || action == "create") {
            return true;
        }
        // Deny all other actions for editors
        return false;
    }
    // "viewer" allowed actions: "view" only
    else if (role == "viewer") {

        if (action == "view") {
            return true;
        }
        // Deny all other actions for viewers
        return false;
    }

    // Any unknown/invalid role will be denied access (false).
    return false;
}
