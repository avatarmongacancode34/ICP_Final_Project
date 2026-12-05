#include "AcademicService.h"
#include "../models/Faculty.h"
#include "../models/Student.h"
#include "../utils/Utils.h"

using namespace System::Collections::Generic;
using namespace MySql::Data::MySqlClient;
using namespace System;

namespace UARMS {

AcademicService::AcademicService(DatabaseManager^ dbManager) {
    db = dbManager;
    currentUser = nullptr;
}

void AcademicService::SetCurrentUser(Person^ user) { currentUser = user; }

static String^ LetterForScore(double score, double% points) {
    // One grading scale keeps letter grades and grade points consistent.
    if (score >= 80) { points = 4.0; return "A"; }
    if (score >= 75) { points = 3.5; return "B+"; }
    if (score >= 70) { points = 3.0; return "B"; }
    if (score >= 65) { points = 2.5; return "C+"; }
    if (score >= 60) { points = 2.0; return "C"; }
    if (score >= 55) { points = 1.5; return "D+"; }
    if (score >= 50) { points = 1.0; return "D"; }
    points = 0.0; return "F";
}

bool AcademicService::EnrollStudent(int studentId, int courseId, int semesterId) {
    if (currentUser == nullptr || (currentUser->GetRole() != "Admin" && currentUser->GetRole() != "Student")) return false;
    if (currentUser->GetRole() == "Student" && safe_cast<Student^>(currentUser)->student_id != studentId) return false;
    MySqlDataReader^ r = db->ExecuteReader("SELECT registration_deadline FROM semester WHERE semester_id=@p0 AND is_current=1", gcnew array<Object^>{ semesterId });
    if (r == nullptr || !r->Read()) { if (r != nullptr) r->Close(); return false; }
    DateTime deadline = Convert::ToDateTime(r[0]); r->Close(); if (DateTime::Today > deadline) { Console::WriteLine("Registration deadline has passed."); return false; }
    r = db->ExecuteReader("SELECT course_id FROM course WHERE course_id=@p0 AND is_active=1", gcnew array<Object^>{ courseId });
    bool active = r != nullptr && r->Read(); if (r != nullptr) r->Close(); if (!active) return false;
    int duplicate = db->ExecuteNonQuery("INSERT INTO enrollment(student_id,course_id,semester_id,enrollment_date,enrollment_status) VALUES(@p0,@p1,@p2,CURDATE(),'Enrolled')", gcnew array<Object^>{ studentId, courseId, semesterId });
    return duplicate > 0;
}

bool AcademicService::DropEnrollment(int enrollmentId) {
    if (currentUser == nullptr) return false;
    MySqlDataReader^ deadlineReader = db->ExecuteReader("SELECT s.registration_deadline FROM enrollment e JOIN semester s ON s.semester_id=e.semester_id WHERE e.enrollment_id=@p0 AND s.is_current=1", gcnew array<Object^>{ enrollmentId });
    if (deadlineReader == nullptr || !deadlineReader->Read()) { if (deadlineReader != nullptr) deadlineReader->Close(); return false; }
    DateTime deadline=Convert::ToDateTime(deadlineReader[0]); deadlineReader->Close();
    if(DateTime::Today>deadline) { Console::WriteLine("The registration deadline has passed."); return false; }
    if (currentUser->GetRole() == "Student")
        return db->ExecuteNonQuery("UPDATE enrollment SET enrollment_status='Dropped' WHERE enrollment_id=@p0 AND student_id=@p1 AND enrollment_status='Enrolled'", gcnew array<Object^>{ enrollmentId, safe_cast<Student^>(currentUser)->student_id }) > 0;
    if (currentUser->GetRole() != "Admin") return false;
    return db->ExecuteNonQuery("UPDATE enrollment SET enrollment_status='Dropped' WHERE enrollment_id=@p0 AND enrollment_status='Enrolled'", gcnew array<Object^>{ enrollmentId }) > 0;
}

bool AcademicService::RecordGrade(Grade^ grade) {
    if (grade == nullptr || currentUser == nullptr || currentUser->GetRole() != "Faculty") return false;
    Faculty^ faculty = safe_cast<Faculty^>(currentUser);
    if (faculty->faculty_id != grade->faculty_id || !Utils::IsScoreInRange(grade->continuous_assessment_score, 0, 100) || !Utils::IsScoreInRange(grade->exam_score, 0, 100) || grade->continuous_assessment_score + grade->exam_score > 100) return false;
    MySqlDataReader^ r = db->ExecuteReader("SELECT e.course_id,e.semester_id FROM enrollment e WHERE e.enrollment_id=@p0", gcnew array<Object^>{ grade->enrollment_id });
    if (r == nullptr || !r->Read()) { if (r != nullptr) r->Close(); return false; }
    int course = Convert::ToInt32(r[0]), semester = Convert::ToInt32(r[1]); r->Close();
    r = db->ExecuteReader("SELECT course_id FROM faculty_course WHERE faculty_id=@p0 AND course_id=@p1 AND semester_id=@p2", gcnew array<Object^>{ faculty->faculty_id, course, semester });
    bool assigned = r != nullptr && r->Read(); if (r != nullptr) r->Close(); if (!assigned) return false;
    grade->total_score = grade->continuous_assessment_score + grade->exam_score;
    grade->letter_grade = LetterForScore(grade->total_score, grade->grade_point);
    String^ sql = "INSERT INTO grade(enrollment_id,faculty_id,continuous_assessment_score,exam_score,total_score,letter_grade,grade_point,date_recorded) VALUES(@p0,@p1,@p2,@p3,@p4,@p5,@p6,CURDATE()) ON DUPLICATE KEY UPDATE faculty_id=@p1,continuous_assessment_score=@p2,exam_score=@p3,total_score=@p4,letter_grade=@p5,grade_point=@p6,date_recorded=CURDATE()";
    return db->ExecuteNonQuery(sql, gcnew array<Object^>{ grade->enrollment_id, faculty->faculty_id, grade->continuous_assessment_score, grade->exam_score, grade->total_score, grade->letter_grade, grade->grade_point }) > 0;
}

List<Course^>^ AcademicService::GetCoursesByDepartment(int departmentId) {
    List<Course^>^ courses = gcnew List<Course^>();
    MySqlDataReader^ r = db->ExecuteReader("SELECT course_id,department_id,course_code,course_title,credit_hours,description,academic_level,is_active FROM course WHERE department_id=@p0 AND is_active=1 ORDER BY course_code", gcnew array<Object^>{ departmentId });
    if (r == nullptr) return courses;
    while (r->Read()) { Course^ c = gcnew Course(); c->course_id=Convert::ToInt32(r[0]); c->department_id=Convert::ToInt32(r[1]); c->course_code=r[2]->ToString(); c->course_title=r[3]->ToString(); c->credit_hours=Convert::ToInt32(r[4]); c->description=r[5]->ToString(); c->academic_level=r[6]->ToString(); c->is_active=Convert::ToBoolean(r[7]); courses->Add(c); }
    r->Close(); return courses;
}

double AcademicService::CalculateCGPA(int studentId) {
    if(currentUser==nullptr || (currentUser->GetRole()!="Admin" && currentUser->GetRole()!="Faculty" && (currentUser->GetRole()!="Student" || safe_cast<Student^>(currentUser)->student_id!=studentId))) return 0.0;
    MySqlDataReader^ r = db->ExecuteReader("SELECT SUM(g.grade_point*c.credit_hours)/NULLIF(SUM(c.credit_hours),0) FROM enrollment e JOIN grade g ON g.enrollment_id=e.enrollment_id JOIN course c ON c.course_id=e.course_id WHERE e.student_id=@p0 AND e.enrollment_status='Completed'", gcnew array<Object^>{ studentId });
    if (r == nullptr || !r->Read() || r[0] == DBNull::Value) { if (r != nullptr) r->Close(); return 0.0; }
    double value = Convert::ToDouble(r[0]); r->Close(); return value;
}

}

