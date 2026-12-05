#pragma once

using namespace System;

namespace UARMS {

public ref class Person abstract {
public:
    property int person_id;
    property System::String^ first_name;
    property System::String^ last_name;
    property System::DateTime date_of_birth;
    property System::String^ gender;
    property System::String^ nationality;
    property System::String^ email;
    property System::String^ phone;
    property System::String^ password_hash;
    property System::String^ user_role;
    property System::String^ account_status;

    Person();

    // Pure virtual method implemented by Student, Faculty, and Admin
    virtual System::String^ GetRole() = 0;
    virtual void displayMenu();

    bool VerifyPassword(System::String^ password);
    System::String^ GetFullName();
};

}

}