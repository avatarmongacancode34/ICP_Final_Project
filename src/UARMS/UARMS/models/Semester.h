#pragma once

using namespace System;

namespace UARMS {

    public ref class Semester {
    private:
        int semester_id;
        String^ academic_year;
        String^ semester_name;
        DateTime start_date;
        DateTime end_date;
        DateTime registration_deadline;
        bool is_current;

    public:
        Semester() {
            semester_id = 0;
            academic_year = "";
            semester_name = "";
            start_date = DateTime::MinValue;
            end_date = DateTime::MinValue;
            registration_deadline = DateTime::MinValue;
            is_current = false;
        }

        property int SemesterId { int get() { return semester_id; } void set(int v) { semester_id = v; } }
        property String^ AcademicYear { String^ get() { return academic_year; } void set(String^ v) { academic_year = v; } }
        property String^ SemesterName { String^ get() { return semester_name; } void set(String^ v) { semester_name = v; } }
        property DateTime StartDate { DateTime get() { return start_date; } void set(DateTime v) { start_date = v; } }
        property DateTime EndDate { DateTime get() { return end_date; } void set(DateTime v) { end_date = v; } }
        property DateTime RegistrationDeadline { DateTime get() { return registration_deadline; } void set(DateTime v) { registration_deadline = v; } }
        property bool IsCurrent { bool get() { return is_current; } void set(bool v) { is_current = v; } }

        bool isRegistrationOpen() {
            return is_current && DateTime::Now.Date <= registration_deadline.Date;
        }
    };

}

