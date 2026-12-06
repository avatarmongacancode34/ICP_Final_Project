#pragma once

namespace UARMS {

public ref class Department {
public:
    property int department_id;
    property System::String^ department_name;
    property System::String^ department_code;
    property int head_of_department_id;
    property System::String^ office_location;

    Department() {
        department_id = 0;
        department_name = System::String::Empty;
        department_code = System::String::Empty;
        head_of_department_id = 0;
        office_location = System::String::Empty;
    }
};

public ref class Program {
public:
    property int program_id;
    property int department_id;
    property System::String^ program_name;
    property System::String^ program_code;
    property System::String^ degree_type;
    property int duration_years;
    property int total_credits_required;

    Program() {
        program_id = 0;
        department_id = 0;
        program_name = System::String::Empty;
        program_code = System::String::Empty;
        degree_type = System::String::Empty;
        duration_years = 0;
        total_credits_required = 0;
    }
};

public ref class Course {
public:
    property int course_id;
    property int department_id;
    property System::String^ course_code;
    property System::String^ course_title;
    property int credit_hours;
    property System::String^ description;
    property System::String^ academic_level;
    property bool is_active;

    Course() {
        course_id = 0;
        department_id = 0;
        course_code = System::String::Empty;
        course_title = System::String::Empty;
        credit_hours = 0;
        description = System::String::Empty;
        academic_level = System::String::Empty;
        is_active = true;
    }
};

public ref class ProgramCourse {
public:
    property int program_id;
    property int course_id;
    property System::String^ course_type;
    property int recommended_semester;

    ProgramCourse() {
        program_id = 0;
        course_id = 0;
        course_type = System::String::Empty;
        recommended_semester = 0;
    }
};

public ref class FacultyCourse {
public:
    property int faculty_id;
    property int course_id;
    property int semester_id;

    FacultyCourse() {
        faculty_id = 0;
        course_id = 0;
        semester_id = 0;
    }
};

public ref class Semester {
public:
    property int semester_id;
    property System::String^ academic_year;
    property System::String^ semester_name;
    property System::DateTime start_date;
    property System::DateTime end_date;
    property System::DateTime registration_deadline;
    property bool is_current;

    Semester() {
        semester_id = 0;
        academic_year = System::String::Empty;
        semester_name = System::String::Empty;
        is_current = false;
    }
};

public ref class Enrollment {
public:
    property int enrollment_id;
    property int student_id;
    property int course_id;
    property int semester_id;
    property System::DateTime enrollment_date;
    property System::String^ enrollment_status;

    Enrollment() {
        enrollment_id = 0;
        student_id = 0;
        course_id = 0;
        semester_id = 0;
        enrollment_status = System::String::Empty;
    }
};

public ref class Grade {
public:
    property int grade_id;
    property int enrollment_id;
    property int faculty_id;
    property double continuous_assessment_score;
    property double exam_score;
    property double total_score;
    property System::String^ letter_grade;
    property double grade_point;
    property System::DateTime date_recorded;

    Grade() {
        grade_id = 0;
        enrollment_id = 0;
        faculty_id = 0;
        continuous_assessment_score = 0.0;
        exam_score = 0.0;
        total_score = 0.0;
        letter_grade = System::String::Empty;
        grade_point = 0.0;
    }
};

public ref class Fee {
public:
    property int fee_id;
    property int student_id;
    property int semester_id;
    property System::String^ fee_type;
    property double amount_due;
    property double amount_paid;
    property System::DateTime due_date;
    property System::String^ payment_status;

    Fee() {
        fee_id = 0;
        student_id = 0;
        semester_id = 0;
        fee_type = System::String::Empty;
        amount_due = 0.0;
        amount_paid = 0.0;
        payment_status = System::String::Empty;
    }

    double GetBalance() {
        return amount_due - amount_paid;
    }
};

public ref class Payment {
public:
    property int payment_id;
    property int fee_id;
    property int admin_id;
    property double amount;
    property System::DateTime payment_date;
    property System::String^ payment_method;
    property System::String^ receipt_number;

    Payment() {
        payment_id = 0;
        fee_id = 0;
        admin_id = 0;
        amount = 0.0;
        payment_method = System::String::Empty;
        receipt_number = System::String::Empty;
    }
};

}

