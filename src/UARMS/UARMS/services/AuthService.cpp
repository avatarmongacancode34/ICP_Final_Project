#include "AuthService.h"
#include "../models/Student.h"
#include "../models/Faculty.h"
#include "../models/Admin.h"
#include "../utils/Utils.h"

using namespace System;
using namespace MySql::Data::MySqlClient;

namespace UARMS {

AuthService::AuthService(DatabaseManager^ dbManager) { db = dbManager; loggedInUser = nullptr; }

Person^ AuthService::Login(String^ username, String^ password) {
    MySqlDataReader^ reader = db->ExecuteReader(
        "SELECT person_id, first_name, middle_name, last_name, username, password_hash, user_role, account_status "
        "FROM person WHERE username=@p0", gcnew array<Object^>{ username });
    if (reader == nullptr) return nullptr;
    if (!reader->Read()) { reader->Close(); return nullptr; }
    String^ role = reader["user_role"]->ToString();
    String^ status = reader["account_status"]->ToString();
    bool valid = String::Equals(status, "Active", StringComparison::OrdinalIgnoreCase) &&
        Utils::VerifyPasswordHash(password, reader["password_hash"]->ToString());
    int personId = Convert::ToInt32(reader["person_id"]);
    String^ first = reader["first_name"]->ToString();
    String^ last = reader["last_name"]->ToString();
    String^ middle = reader["middle_name"] == DBNull::Value ? String::Empty : reader["middle_name"]->ToString();
    String^ userName = reader["username"]->ToString();
    reader->Close();
    if (!valid) return nullptr;

    Person^ person = nullptr;
    String^ detailQuery = String::Empty;
    if (role == "Student") detailQuery = "SELECT student_id FROM student WHERE person_id=@p0";
    else if (role == "Faculty") detailQuery = "SELECT faculty_id FROM faculty WHERE person_id=@p0";
    else if (role == "Admin") detailQuery = "SELECT admin_id FROM admin WHERE person_id=@p0";
    else return nullptr;

    if (role == "Student") person = gcnew Student();
    else if (role == "Faculty") person = gcnew Faculty();
    else person = gcnew Admin();
    person->person_id = personId; person->first_name = first; person->middle_name = middle;
    person->last_name = last; person->username = userName; person->user_role = role;
    MySqlDataReader^ details = db->ExecuteReader(detailQuery, gcnew array<Object^>{ personId });
    if (details != nullptr && details->Read()) {
        int roleId = Convert::ToInt32(details[0]);
        if (role == "Student") safe_cast<Student^>(person)->student_id = roleId;
        else if (role == "Faculty") safe_cast<Faculty^>(person)->faculty_id = roleId;
        else safe_cast<Admin^>(person)->admin_id = roleId;
        details->Close();
    }
    loggedInUser = person;
    return person;
}

void AuthService::Logout() { loggedInUser = nullptr; }
Person^ AuthService::GetLoggedInUser() { return loggedInUser; }

}
