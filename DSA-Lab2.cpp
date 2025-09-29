#include <iostream>
using namespace std;

struct User {
    string username;
    string password;
    string role; // Authorization role:"admin", "editor", "viewer"
    User* next;

    User(const string& u, const string& p, const string& r = "viewer")
    {
        username = u;
        password = p;
        role = r;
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

