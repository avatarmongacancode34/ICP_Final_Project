#pragma once
#include "../core/Person.h"

namespace UARMS {

public ref class Admin : public Person {
public:
    // person_id is inherited from Person
    property int admin_id;
    property int department_id;
    property System::String^ role_or_position;
    property System::String^ access_level;
    property System::String^ employment_status;

    public:
        Admin() : Person() {
            admin_id = 0;
            department_id = 0;
            role_or_position = "";
            access_level = "";
            employment_status = "Active";
            UserRole = "Admin";
        }

    virtual System::String^ GetRole() override;
    virtual void displayMenu() override;
    bool CaptureStudent();
    void GenerateTranscript(int studentId);
};

        virtual String^ getRole() override {
            return String::IsNullOrEmpty(UserRole) ? "Admin" : UserRole;
        }

        virtual void displayMenu() override {
        }
    };

}
