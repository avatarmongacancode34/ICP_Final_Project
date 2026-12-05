#pragma once

#include "../core/Person.h"

namespace UARMS {

public ref class Faculty : public Person {
public:
    // person_id is inherited from Person
    property int faculty_id;
    property int department_id;
    property System::String^ academic_rank;
    property System::String^ specialization;
    property System::String^ employment_type;
    property System::DateTime employment_date;
    property System::DateTime date_available;
    property int years_of_experience;
    property System::String^ highest_education;
    property System::String^ university_attended;
    property System::String^ office_location;
    property System::String^ employment_status;

    Faculty();

    virtual System::String^ GetRole() override;
    virtual void displayMenu() override;
    bool AssignGrade(int enrollmentId);
    void ViewAssignedCourses();
};

}

