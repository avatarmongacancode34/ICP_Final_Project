#pragma once
#include "../core/Person.h"

namespace UARMS {

    public ref class Admin : public Person {
    private:
        int admin_id;
        int department_id;
        String^ role_or_position;
        String^ access_level;
        String^ employment_status;

    public:
        Admin() : Person() {
            admin_id = 0;
            department_id = 0;
            role_or_position = "";
            access_level = "";
            employment_status = "Active";
            UserRole = "Admin";
        }

        property int AdminId { int get() { return admin_id; } void set(int v) { admin_id = v; } }
        property int DepartmentId { int get() { return department_id; } void set(int v) { department_id = v; } }
        property String^ RoleOrPosition { String^ get() { return role_or_position; } void set(String^ v) { role_or_position = v; } }
        property String^ AccessLevel { String^ get() { return access_level; } void set(String^ v) { access_level = v; } }
        property String^ EmploymentStatus { String^ get() { return employment_status; } void set(String^ v) { employment_status = v; } }

        virtual String^ getRole() override {
            return String::IsNullOrEmpty(UserRole) ? "Admin" : UserRole;
        }

        virtual void displayMenu() override {
        }
    };

}
