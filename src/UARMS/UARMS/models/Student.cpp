#include "Student.h"

using namespace System;

namespace UARMS {

Student::Student() {
    user_role = "Student";
    student_id = 0;
    program_id = 0;
    expected_graduation_year = 0;
    academic_level = String::Empty;
    enrollment_status = String::Empty;
    previous_school = String::Empty;
    entry_qualification = String::Empty;
    guardian_name = String::Empty;
    guardian_phone = String::Empty;
    financial_aid_status = String::Empty;
    cgpa = 0.0;
}

String^ Student::GetRole() {
    return "Student";
}

void Student::displayMenu() { Console::WriteLine("Student: register/drop courses, transcript, fees, logout"); }

bool Student::RegisterCourse(int courseId) {
    // TODO: Delegate course registration to AcademicService
    (void)courseId;
    return false;
}

void Student::ViewTranscript() {
    // TODO: Retrieve and display student transcript
}

}

