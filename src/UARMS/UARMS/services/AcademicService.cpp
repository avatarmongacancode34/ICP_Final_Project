#include "AcademicService.h"

using namespace System::Collections::Generic;

namespace UARMS {

AcademicService::AcademicService(DatabaseManager^ dbManager) {
    db = dbManager;
}

bool AcademicService::EnrollStudent(int studentId, int courseId, int semesterId) {
    // TODO: Check registration deadline and insert Enrollment record
    (void)studentId;
    (void)courseId;
    (void)semesterId;
    return false;
}

bool AcademicService::DropEnrollment(int enrollmentId) {
    // TODO: Update Enrollment status to Dropped
    (void)enrollmentId;
    return false;
}

bool AcademicService::RecordGrade(Grade^ grade) {
    // TODO: Compute total_score, letter_grade, grade_point and save Grade record
    (void)grade;
    return false;
}

List<Course^>^ AcademicService::GetCoursesByDepartment(int departmentId) {
    // TODO: Query active courses for the specified department
    (void)departmentId;
    return gcnew List<Course^>();
}

double AcademicService::CalculateCGPA(int studentId) {
    // TODO: Calculate weighted CGPA across completed enrollments
    (void)studentId;
    return 0.0;
}

}

