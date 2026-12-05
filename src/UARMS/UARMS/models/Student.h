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
    property double cgpa;

        property int StudentId { int get() { return student_id; } void set(int v) { student_id = v; } }
        property int ProgramId { int get() { return program_id; } void set(int v) { program_id = v; } }
        property DateTime AdmissionDate { DateTime get() { return admission_date; } void set(DateTime v) { admission_date = v; } }
        property int ExpectedGraduationYear { int get() { return expected_graduation_year; } void set(int v) { expected_graduation_year = v; } }
        property String^ AcademicLevel { String^ get() { return academic_level; } void set(String^ v) { academic_level = v; } }
        property String^ EnrollmentStatus { String^ get() { return enrollment_status; } void set(String^ v) { enrollment_status = v; } }
        property double CGPA { double get() { return cgpa; } void set(double v) { cgpa = v; } }

    virtual System::String^ GetRole() override;
    virtual void displayMenu() override;
    bool RegisterCourse(int courseId);
    void ViewTranscript();
};

        virtual void displayMenu() override {
        }
    };

}