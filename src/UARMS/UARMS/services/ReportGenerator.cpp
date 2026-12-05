#include "ReportGenerator.h"
#include "../core/Person.h"
#include "../models/Student.h"
#include "../models/Faculty.h"
#include "../models/Admin.h"
#include "../utils/Utils.h"
#include <cmath>

using namespace System;
using namespace System::Text;
using namespace MySql::Data::MySqlClient;

namespace UARMS {

ReportGenerator::ReportGenerator(DatabaseManager^ dbManager) {
    db = dbManager;
    currentUser = nullptr;
}

void ReportGenerator::SetCurrentUser(Person^ user) { currentUser=user; }

String^ ReportGenerator::GenerateStudentTranscript(int studentId) {
    if(currentUser==nullptr) return "Please sign in first.";
    if(currentUser->GetRole()=="Student" && safe_cast<Student^>(currentUser)->student_id!=studentId) return "You may only view your own transcript.";
    if(currentUser->GetRole()!="Student" && currentUser->GetRole()!="Admin") return "Access denied.";
    StringBuilder^ output=gcnew StringBuilder();
    MySqlDataReader^ r=db->ExecuteReader("SELECT p.first_name,p.last_name,c.course_code,c.course_title,c.credit_hours,s.academic_year,s.semester_name,g.letter_grade,g.grade_point,g.total_score FROM student st JOIN person p ON p.person_id=st.person_id JOIN enrollment e ON e.student_id=st.student_id JOIN course c ON c.course_id=e.course_id JOIN semester s ON s.semester_id=e.semester_id LEFT JOIN grade g ON g.enrollment_id=e.enrollment_id WHERE st.student_id=@p0 ORDER BY s.start_date,c.course_code",gcnew array<Object^>{studentId});
    if(r==nullptr) return "Transcript unavailable.";
    output->AppendLine("Student Transcript");
    while(r->Read()) { String^ letter=r[7]==DBNull::Value?"Pending":r[7]->ToString(); double points=r[8]==DBNull::Value?0.0:Convert::ToDouble(r[8]); output->AppendFormat("{0} {1} | {2} {3} | {4} credits | {5} {6} | {7} | {8:F2}\n",r[0],r[1],r[2],r[3],r[4],r[5],r[6],letter,points); }
    r->Close(); return output->ToString();
}

String^ ReportGenerator::GenerateCourseRoster(int courseId, int semesterId) {
    if(currentUser==nullptr || (currentUser->GetRole()!="Faculty" && currentUser->GetRole()!="Admin")) return "Access denied.";
    if(currentUser->GetRole()=="Faculty") { Faculty^ f=safe_cast<Faculty^>(currentUser); MySqlDataReader^ check=db->ExecuteReader("SELECT course_id FROM faculty_course WHERE faculty_id=@p0 AND course_id=@p1 AND semester_id=@p2",gcnew array<Object^>{f->faculty_id,courseId,semesterId}); bool allowed=check!=nullptr&&check->Read(); if(check!=nullptr)check->Close(); if(!allowed)return "You are not assigned to this course."; }
    StringBuilder^ output=gcnew StringBuilder("Course Roster\n");
    MySqlDataReader^ r=db->ExecuteReader("SELECT st.student_id,p.first_name,p.last_name,p.email FROM enrollment e JOIN student st ON st.student_id=e.student_id JOIN person p ON p.person_id=st.person_id WHERE e.course_id=@p0 AND e.semester_id=@p1 AND e.enrollment_status='Enrolled' ORDER BY p.last_name,p.first_name",gcnew array<Object^>{courseId,semesterId});
    if(r==nullptr) return "Roster unavailable.";
    while(r->Read()) output->AppendFormat("{0}: {1} {2} ({3})\n",r[0],r[1],r[2],r[3]); r->Close(); return output->ToString();
}

String^ ReportGenerator::GenerateFeeSummaryReport(int semesterId) {
    if(currentUser==nullptr || currentUser->GetRole()!="Admin") return "Access denied.";
    MySqlDataReader^ r=db->ExecuteReader("SELECT COUNT(*),COALESCE(SUM(amount_due),0),COALESCE(SUM(amount_paid),0),COALESCE(SUM(amount_due-amount_paid),0) FROM fee WHERE semester_id=@p0",gcnew array<Object^>{semesterId});
    if(r==nullptr||!r->Read()) { if(r!=nullptr) r->Close(); return "Fee report unavailable."; }
    String^ result=String::Format("Fees: {0} records, due {1:C}, paid {2:C}, outstanding {3:C}",r[0],r[1],r[2],r[3]); r->Close(); return result;
}

String^ ReportGenerator::GenerateGraduatingList() {
    if(currentUser==nullptr || currentUser->GetRole()!="Admin") return "Access denied.";
    // Named thresholds make the degree classification easy to explain and adjust.
    const double FIRST_CLASS=3.60, SECOND_UPPER=3.00, SECOND_LOWER=2.50, THIRD_CLASS=2.00;
    StringBuilder^ output=gcnew StringBuilder("Qualified Graduating Students\n");
    MySqlDataReader^ r=db->ExecuteReader("SELECT st.student_id,p.first_name,p.last_name,pr.total_credits_required,COALESCE(SUM(CASE WHEN g.grade_point>0 THEN c.credit_hours ELSE 0 END),0),COALESCE(SUM(g.grade_point*c.credit_hours)/NULLIF(SUM(CASE WHEN g.grade_point>0 THEN c.credit_hours ELSE 0 END),0),0) FROM student st JOIN person p ON p.person_id=st.person_id JOIN program pr ON pr.program_id=st.program_id LEFT JOIN enrollment e ON e.student_id=st.student_id AND e.enrollment_status='Completed' LEFT JOIN grade g ON g.enrollment_id=e.enrollment_id LEFT JOIN course c ON c.course_id=e.course_id GROUP BY st.student_id,p.first_name,p.last_name,pr.total_credits_required ORDER BY p.last_name,p.first_name");
    if(r==nullptr) return "Graduation report unavailable.";
    while(r->Read()) { int passed=Convert::ToInt32(r[4]); if(passed<Convert::ToInt32(r[3])) continue; double gpa=Convert::ToDouble(r[5]); String^ rank="Pass"; if(gpa>=FIRST_CLASS) rank="First Class"; else if(gpa>=SECOND_UPPER) rank="Second Class Upper"; else if(gpa>=SECOND_LOWER) rank="Second Class Lower"; else if(gpa>=THIRD_CLASS) rank="Third Class"; output->AppendFormat("{0} {1}: CGPA {2:F2}, {3}\n",r[1],r[2],gpa,rank); }
    r->Close(); return output->ToString();
}

}

