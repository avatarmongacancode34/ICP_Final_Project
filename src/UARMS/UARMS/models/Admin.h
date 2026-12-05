#pragma once

#include "../core/Person.h"

namespace UARMS {

public ref class Admin : public Person {
public:
    // person_id is inherited from Person
    property int admin_id;
    property int department_id;
    property System::String^ office_or_department;
    property System::String^ role_or_position;
    property System::String^ access_level;
    property System::String^ employment_type;
    property System::DateTime employment_date;
    property System::String^ employment_status;

    Admin();

    virtual System::String^ GetRole() override;
    virtual void displayMenu() override;
    bool CaptureStudent();
    void GenerateTranscript(int studentId);
};

}

