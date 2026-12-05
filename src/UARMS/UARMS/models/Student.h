#pragma once
#include "../core/Person.h"

namespace UARMS {

    public ref class Student : public Person {
    private:
        int student_id;
        int program_id;
        DateTime admission_date;
        int expected_graduation_year;
        String^ academic_level;
        String^ enrollment_status;
        double cgpa;

    public:
        Student() : Person() {
            student_id = 0;
            program_id = 0;
            admission_date = DateTime::MinValue;
            expected_graduation_year = 0;
            academic_level = "100";
            enrollment_status = "Active";
            cgpa = 0.0;
            UserRole = "Student";
        }

        property int StudentId { int get() { return student_id; } void set(int v) { student_id = v; } }
        property int ProgramId { int get() { return program_id; } void set(int v) { program_id = v; } }
        property DateTime AdmissionDate { DateTime get() { return admission_date; } void set(DateTime v) { admission_date = v; } }
        property int ExpectedGraduationYear { int get() { return expected_graduation_year; } void set(int v) { expected_graduation_year = v; } }
        property String^ AcademicLevel { String^ get() { return academic_level; } void set(String^ v) { academic_level = v; } }
        property String^ EnrollmentStatus { String^ get() { return enrollment_status; } void set(String^ v) { enrollment_status = v; } }
        property double CGPA { double get() { return cgpa; } void set(double v) { cgpa = v; } }

        virtual String^ getRole() override {
            return "Student";
        }

        virtual void displayMenu() override {
        }
    };

}