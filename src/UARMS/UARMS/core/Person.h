#pragma once

namespace UARMS {

public ref class Person abstract {
public:
    property int person_id;
    property System::String^ title;
    property System::String^ first_name;
    property System::String^ middle_name;
    property System::String^ last_name;
    property System::DateTime date_of_birth;
    property System::String^ gender;
    property System::String^ nationality;
    property System::String^ email;
    property System::String^ phone;
    property System::String^ street_address;
    property System::String^ digital_address;
    property System::String^ city;
    property System::String^ region;
    property System::String^ country;
    property System::String^ emergency_contact_name;
    property System::String^ emergency_contact_phone;
    property System::String^ username;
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

