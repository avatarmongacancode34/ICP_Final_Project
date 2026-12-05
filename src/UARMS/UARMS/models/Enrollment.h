#pragma once

using namespace System;

namespace UARMS {

    public ref class Enrollment {
    private:
        int enrollment_id;
        int student_id;
        int course_id;
        int semester_id;
        DateTime enrollment_date;
        String^ enrollment_status;

    public:
        Enrollment() {
            enrollment_id = 0;
            student_id = 0;
            course_id = 0;
            semester_id = 0;
            enrollment_date = DateTime::MinValue;
            enrollment_status = "Enrolled";
        }

        property int EnrollmentId { int get() { return enrollment_id; } void set(int v) { enrollment_id = v; } }
        property int StudentId { int get() { return student_id; } void set(int v) { student_id = v; } }
        property int CourseId { int get() { return course_id; } void set(int v) { course_id = v; } }
        property int SemesterId { int get() { return semester_id; } void set(int v) { semester_id = v; } }
        property DateTime EnrollmentDate { DateTime get() { return enrollment_date; } void set(DateTime v) { enrollment_date = v; } }
        property String^ EnrollmentStatus { String^ get() { return enrollment_status; } void set(String^ v) { enrollment_status = v; } }
    };

}

