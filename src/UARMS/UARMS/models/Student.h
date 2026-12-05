#pragma once

#include "../core/Person.h"

namespace UARMS {

public ref class Student : public Person {
public:
    // person_id is inherited from Person
    property int student_id;
    property int program_id;
    property System::DateTime admission_date;
    property int expected_graduation_year;
    property System::String^ academic_level;
    property System::String^ enrollment_status;
    property System::String^ previous_school;
    property System::String^ entry_qualification;
    property System::String^ guardian_name;
    property System::String^ guardian_phone;
    property System::String^ financial_aid_status;
    property double cgpa;

    Student();

    virtual System::String^ GetRole() override;
    virtual void displayMenu() override;
    bool RegisterCourse(int courseId);
    void ViewTranscript();
};

}

