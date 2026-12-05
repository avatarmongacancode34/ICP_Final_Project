#pragma once

using namespace System;

namespace UARMS {

    public ref class Person abstract {
    private:
        int person_id;
        String^ first_name;
        String^ last_name;
        DateTime date_of_birth;
        String^ gender;
        String^ nationality;
        String^ email;
        String^ phone;
        String^ password_hash;
        String^ user_role;
        String^ account_status;

    public:
        Person() {
            person_id = 0;
            first_name = "";
            last_name = "";
            date_of_birth = DateTime::MinValue;
            gender = "";
            nationality = "";
            email = "";
            phone = "";
            password_hash = "";
            user_role = "";
            account_status = "Active";
        }

        property int PersonId{ int get() { return person_id; } void set(int v) { person_id = v; } }
        property String^ FirstName{ String ^ get() { return first_name; } void set(String ^ v) { first_name = v; } }
        property String^ LastName{ String ^ get() { return last_name; } void set(String ^ v) { last_name = v; } }
        property DateTime DateOfBirth{ DateTime get() { return date_of_birth; } void set(DateTime v) { date_of_birth = v; } }
        property String^ Gender{ String ^ get() { return gender; } void set(String ^ v) { gender = v; } }
        property String^ Nationality{ String ^ get() { return nationality; } void set(String ^ v) { nationality = v; } }
        property String^ Email{ String ^ get() { return email; } void set(String ^ v) { email = v; } }
        property String^ Phone{ String ^ get() { return phone; } void set(String ^ v) { phone = v; } }
        property String^ PasswordHash{ String ^ get() { return password_hash; } void set(String ^ v) { password_hash = v; } }
        property String^ UserRole{ String ^ get() { return user_role; } void set(String ^ v) { user_role = v; } }
        property String^ AccountStatus{ String ^ get() { return account_status; } void set(String ^ v) { account_status = v; } }

        virtual String^ getRole() abstract;
        virtual void displayMenu() abstract;

        bool verifyPassword(String^ pw) {
            return password_hash == pw;
        }

        String^ getFullName() {
            return first_name + " " + last_name;
        }
    };

}