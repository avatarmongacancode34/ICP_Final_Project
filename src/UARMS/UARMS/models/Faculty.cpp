#include "Faculty.h"

using namespace System;

namespace UARMS {

Faculty::Faculty() {
    user_role = "Faculty";
    faculty_id = 0;
    department_id = 0;
    academic_rank = String::Empty;
    specialization = String::Empty;
    employment_type = String::Empty;
    years_of_experience = 0;
    highest_education = String::Empty;
    university_attended = String::Empty;
    office_location = String::Empty;
    employment_status = String::Empty;
}

String^ Faculty::GetRole() {
    return "Faculty";
}

void Faculty::displayMenu() { Console::WriteLine("Faculty: assigned courses, class roster, enter grades, logout"); }

bool Faculty::AssignGrade(int enrollmentId) {
    // TODO: Record or update grade for the specified enrollment
    (void)enrollmentId;
    return false;
}

void Faculty::ViewAssignedCourses() {
    // TODO: Load and display courses assigned to this faculty member
}

}

