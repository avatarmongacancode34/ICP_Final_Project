#pragma once

using namespace System;

namespace UARMS {

    public ref class Course {
    private:
        int course_id;
        int department_id;
        String^ course_code;
        String^ course_title;
        int credit_hours;
        String^ description;
        String^ academic_level;
        bool is_active;

    public:
        Course() {
            course_id = 0;
            department_id = 0;
            course_code = "";
            course_title = "";
            credit_hours = 3;
            description = "";
            academic_level = "";
            is_active = true;
        }

        property int CourseId { int get() { return course_id; } void set(int v) { course_id = v; } }
        property int DepartmentId { int get() { return department_id; } void set(int v) { department_id = v; } }
        property String^ CourseCode { String^ get() { return course_code; } void set(String^ v) { course_code = v; } }
        property String^ CourseTitle { String^ get() { return course_title; } void set(String^ v) { course_title = v; } }
        property int CreditHours { int get() { return credit_hours; } void set(int v) { credit_hours = v; } }
        property String^ Description { String^ get() { return description; } void set(String^ v) { description = v; } }
        property String^ AcademicLevel { String^ get() { return academic_level; } void set(String^ v) { academic_level = v; } }
        property bool IsActive { bool get() { return is_active; } void set(bool v) { is_active = v; } }
    };

}

