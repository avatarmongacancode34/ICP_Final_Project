#pragma once

using namespace System;

namespace UARMS {

    public ref class FacultyCourse {
    private:
        int faculty_id;
        int course_id;
        int semester_id;

    public:
        FacultyCourse() {
            faculty_id = 0;
            course_id = 0;
            semester_id = 0;
        }

        property int FacultyId { int get() { return faculty_id; } void set(int v) { faculty_id = v; } }
        property int CourseId { int get() { return course_id; } void set(int v) { course_id = v; } }
        property int SemesterId { int get() { return semester_id; } void set(int v) { semester_id = v; } }
    };

}

