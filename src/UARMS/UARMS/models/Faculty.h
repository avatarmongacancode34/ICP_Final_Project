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
    property System::DateTime employment_date;
    property System::String^ office_location;
    property System::String^ employment_status;

    public:
        Faculty() : Person() {
            faculty_id = 0;
            department_id = 0;
            academic_rank = "";
            specialization = "";
            employment_date = DateTime::MinValue;
            office_location = "";
            employment_status = "Active";
            UserRole = "Faculty";
        }

    virtual System::String^ GetRole() override;
    virtual void displayMenu() override;
    bool AssignGrade(int enrollmentId);
    void ViewAssignedCourses();
};

        virtual String^ getRole() override {
            return "Faculty";
        }

        virtual void displayMenu() override {
        }
    };

}
