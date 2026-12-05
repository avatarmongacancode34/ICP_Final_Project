#include "Person.h"
#include "../utils/Utils.h"

using namespace System;

namespace UARMS {

Person::Person() {
    person_id = 0;
    title = String::Empty;
    first_name = String::Empty;
    middle_name = String::Empty;
    last_name = String::Empty;
    gender = String::Empty;
    nationality = String::Empty;
    email = String::Empty;
    phone = String::Empty;
    street_address = String::Empty;
    digital_address = String::Empty;
    city = String::Empty;
    region = String::Empty;
    country = String::Empty;
    emergency_contact_name = String::Empty;
    emergency_contact_phone = String::Empty;
    username = String::Empty;
    password_hash = String::Empty;
    user_role = String::Empty;
    account_status = String::Empty;
}

bool Person::VerifyPassword(String^ password) {
    return Utils::VerifyPasswordHash(password, password_hash);
}

void Person::displayMenu() { Console::WriteLine("Signed in as {0}", GetRole()); }

String^ Person::GetFullName() {
    if (String::IsNullOrWhiteSpace(middle_name)) {
        return String::Format("{0} {1}", first_name, last_name)->Trim();
    }
    return String::Format("{0} {1} {2}", first_name, middle_name, last_name)->Trim();
}

}

