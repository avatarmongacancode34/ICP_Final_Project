#pragma once
#include "../core/Person.h"

namespace UARMS {

    public ref class Faculty : public Person {
    private:
        int faculty_id;
        int department_id;
        String^ academic_rank;
        String^ specialization;
        DateTime employment_date;
        String^ office_location;
        String^ employment_status;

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

        property int FacultyId { int get() { return faculty_id; } void set(int v) { faculty_id = v; } }
        property int DepartmentId { int get() { return department_id; } void set(int v) { department_id = v; } }
        property String^ AcademicRank { String^ get() { return academic_rank; } void set(String^ v) { academic_rank = v; } }
        property String^ Specialization { String^ get() { return specialization; } void set(String^ v) { specialization = v; } }
        property DateTime EmploymentDate { DateTime get() { return employment_date; } void set(DateTime v) { employment_date = v; } }
        property String^ OfficeLocation { String^ get() { return office_location; } void set(String^ v) { office_location = v; } }
        property String^ EmploymentStatus { String^ get() { return employment_status; } void set(String^ v) { employment_status = v; } }

        virtual String^ getRole() override {
            return "Faculty";
        }

        virtual void displayMenu() override {
        }
    };

}
