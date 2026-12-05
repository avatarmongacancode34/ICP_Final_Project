#pragma once

using namespace System;

namespace UARMS {

    public ref class Grade {
    private:
        int grade_id;
        int enrollment_id;
        int faculty_id;
        double continuous_assessment_score;
        double exam_score;
        double total_score;
        String^ letter_grade;
        double grade_point;
        DateTime date_recorded;

    public:
        Grade() {
            grade_id = 0;
            enrollment_id = 0;
            faculty_id = 0;
            continuous_assessment_score = 0.0;
            exam_score = 0.0;
            total_score = 0.0;
            letter_grade = "";
            grade_point = 0.0;
            date_recorded = DateTime::MinValue;
        }

        property int GradeId { int get() { return grade_id; } void set(int v) { grade_id = v; } }
        property int EnrollmentId { int get() { return enrollment_id; } void set(int v) { enrollment_id = v; } }
        property int FacultyId { int get() { return faculty_id; } void set(int v) { faculty_id = v; } }
        property double ContinuousAssessmentScore { double get() { return continuous_assessment_score; } void set(double v) { continuous_assessment_score = v; } }
        property double ExamScore { double get() { return exam_score; } void set(double v) { exam_score = v; } }
        property double TotalScore { double get() { return total_score; } void set(double v) { total_score = v; } }
        property String^ LetterGrade { String^ get() { return letter_grade; } void set(String^ v) { letter_grade = v; } }
        property double GradePoint { double get() { return grade_point; } void set(double v) { grade_point = v; } }
        property DateTime DateRecorded { DateTime get() { return date_recorded; } void set(DateTime v) { date_recorded = v; } }

        double calculateTotal() {
            total_score = continuous_assessment_score + exam_score;
            return total_score;
        }

        String^ computeLetterGrade() {
            if (total_score >= 80.0) {
                letter_grade = "A";
                grade_point = 4.0;
            }
            else if (total_score >= 75.0) {
                letter_grade = "B+";
                grade_point = 3.5;
            }
            else if (total_score >= 70.0) {
                letter_grade = "B";
                grade_point = 3.0;
            }
            else if (total_score >= 65.0) {
                letter_grade = "C+";
                grade_point = 2.5;
            }
            else if (total_score >= 60.0) {
                letter_grade = "C";
                grade_point = 2.0;
            }
            else if (total_score >= 55.0) {
                letter_grade = "D+";
                grade_point = 1.5;
            }
            else if (total_score >= 50.0) {
                letter_grade = "D";
                grade_point = 1.0;
            }
            else {
                letter_grade = "F";
                grade_point = 0.0;
            }
            return letter_grade;
        }
    };

}

