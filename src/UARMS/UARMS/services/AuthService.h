#pragma once

#include "../core/DatabaseManager.h"
#include "../core/Person.h"

namespace UARMS {

// Loads active users and creates the matching role object.
public ref class AuthService {
private:
    DatabaseManager^ db;
    Person^ loggedInUser;
public:
    // Stores the shared database connection.
    AuthService(DatabaseManager^ dbManager);
    // Verifies an email and password and returns its role object.
    Person^ Login(System::String^ email, System::String^ password);
    // Clears the current user session.
    void Logout();
    // Returns the current user, if one is logged in.
    Person^ GetLoggedInUser();
};

}
