#pragma once

using namespace System;

namespace UARMS {

    public ref class Department {
    private:
        int department_id;
        String^ department_name;
        String^ department_code;
        int head_of_department_id;
        String^ office_location;

    public:
        Department() {
            department_id = 0;
            department_name = "";
            department_code = "";
            head_of_department_id = 0;
            office_location = "";
        }

        property int DepartmentId { int get() { return department_id; } void set(int v) { department_id = v; } }
        property String^ DepartmentName { String^ get() { return department_name; } void set(String^ v) { department_name = v; } }
        property String^ DepartmentCode { String^ get() { return department_code; } void set(String^ v) { department_code = v; } }
        property int HeadOfDepartmentId { int get() { return head_of_department_id; } void set(int v) { head_of_department_id = v; } }
        property String^ OfficeLocation { String^ get() { return office_location; } void set(String^ v) { office_location = v; } }
    };

}

