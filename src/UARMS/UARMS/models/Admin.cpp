#include "Admin.h"

using namespace System;

namespace UARMS {

Admin::Admin() {
    user_role = "Admin";
    admin_id = 0;
    department_id = 0;
    office_or_department = String::Empty;
    role_or_position = String::Empty;
    access_level = String::Empty;
    employment_type = String::Empty;
    employment_status = String::Empty;
}

String^ Admin::GetRole() {
    return "Admin";
}

void Admin::displayMenu() { Console::WriteLine("Admin: manage records, fees, payments, reports, logout"); }

bool Admin::CaptureStudent() {
    // TODO: Create a new student record through StudentFinanceService
    return false;
}

void Admin::GenerateTranscript(int studentId) {
    // TODO: Generate an official transcript via ReportGenerator
    (void)studentId;
}

}

