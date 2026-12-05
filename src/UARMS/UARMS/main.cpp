#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "services/AuthService.h"
#include "services/AcademicService.h"
#include "services/StudentFinanceService.h"
#include "services/StaffService.h"
#include "services/ReportGenerator.h"
#include "models/Student.h"
#include "models/Admin.h"
#include "models/Faculty.h"
#include "models/AcademicModels.h"
#include "utils/Utils.h"

using namespace System;
using namespace UARMS;
using namespace MySql::Data::MySqlClient;

static void ShowStudentMenu(Student^ student, DatabaseManager^ db, AcademicService^ academic,
    StudentFinanceService^ finance, ReportGenerator^ reports) {
    bool done=false;
    while(!done) {
        student->displayMenu();
        Console::WriteLine("1 Register course  2 Drop course  3 Transcript  4 My fees  0 Logout");
        int choice=Utils::ReadInt("Choice: ");
        if(choice==1) {
            int course=Utils::ReadInt("Course ID: ");
            MySqlDataReader^ r=db->ExecuteReader("SELECT semester_id FROM semester WHERE is_current=1");
            if(r!=nullptr&&r->Read()) { int sem=Convert::ToInt32(r[0]); r->Close(); Console::WriteLine(academic->EnrollStudent(student->student_id,course,sem)?"Registered.":"Registration failed."); }
            else { if(r!=nullptr) r->Close(); Console::WriteLine("No current semester is open."); }
        } else if(choice==2) {
            int id=Utils::ReadInt("Enrollment ID: "); Console::WriteLine(academic->DropEnrollment(id)?"Course dropped.":"Could not drop that enrollment.");
        } else if(choice==3) Console::WriteLine(reports->GenerateStudentTranscript(student->student_id));
        else if(choice==4) { for each(Fee^ fee in finance->GetFeesByStudent(student->student_id)) Console::WriteLine("{0}: due {1:C}, paid {2:C}, {3}",fee->fee_type,fee->amount_due,fee->amount_paid,fee->payment_status); }
        else if(choice==0) done=true;
        Utils::Pause();
    }
}

static void ShowFacultyMenu(Faculty^ faculty, AcademicService^ academic, ReportGenerator^ reports) {
    bool done=false;
    while(!done) {
        faculty->displayMenu(); Console::WriteLine("1 View roster  2 Record/update grade  0 Logout");
        int choice=Utils::ReadInt("Choice: ");
        if(choice==1) { int course=Utils::ReadInt("Course ID: "); int semester=Utils::ReadInt("Semester ID: "); Console::WriteLine(reports->GenerateCourseRoster(course,semester)); }
        else if(choice==2) { Grade^ g=gcnew Grade(); g->enrollment_id=Utils::ReadInt("Enrollment ID: "); g->faculty_id=faculty->faculty_id; g->continuous_assessment_score=Convert::ToDouble(Utils::ReadLine("Continuous assessment (0-100): ")); g->exam_score=Convert::ToDouble(Utils::ReadLine("Exam score (0-100): ")); Console::WriteLine(academic->RecordGrade(g)?"Grade saved.":"Grade rejected. Check your course assignment and scores."); }
        else if(choice==0) done=true;
        Utils::Pause();
    }
}

static void ShowAdminMenu(Admin^ admin, StudentFinanceService^ finance, StaffService^ staff,
    ReportGenerator^ reports) {
    bool done=false;
    while(!done) {
        admin->displayMenu(); Console::WriteLine("1 Graduating list  2 Student transcript  3 Fee summary  4 List faculty  5 Capture student  0 Logout");
        int choice=Utils::ReadInt("Choice: ");
        if(choice==1) Console::WriteLine(reports->GenerateGraduatingList());
        else if(choice==2) Console::WriteLine(reports->GenerateStudentTranscript(Utils::ReadInt("Student ID: ")));
        else if(choice==3) Console::WriteLine(reports->GenerateFeeSummaryReport(Utils::ReadInt("Semester ID: ")));
        else if(choice==4) { for each(Faculty^ f in staff->GetAllFaculty()) Console::WriteLine("{0}: {1} {2} - {3}",f->faculty_id,f->first_name,f->last_name,f->academic_rank); }
        else if(choice==5) {
            Student^ s=gcnew Student(); s->first_name=Utils::ReadLine("First name: "); s->middle_name=Utils::ReadLine("Middle name (optional): "); s->last_name=Utils::ReadLine("Last name: "); s->email=Utils::ReadLine("Email: "); s->username=Utils::ReadLine("Username: "); s->password_hash=Utils::ReadLine("Temporary password: "); s->program_id=Utils::ReadInt("Program ID: "); s->admission_date=DateTime::Today; s->expected_graduation_year=Utils::ReadInt("Expected graduation year: "); s->academic_level="100"; s->enrollment_status="Active"; Console::WriteLine(finance->RegisterStudent(s)?"Student created.":"Could not create student.");
        }
        else if(choice==0) done=true;
        Utils::Pause();
    }
}

[STAThread]
int main(array<String^>^ args) {
    (void)args;
    Console::WriteLine("University Academic Record Management System");
    DatabaseManager^ db=gcnew DatabaseManager();
    if(!db->Connect()) return 1;
    AuthService^ auth=gcnew AuthService(db);
    AcademicService^ academic=gcnew AcademicService(db);
    StudentFinanceService^ finance=gcnew StudentFinanceService(db);
    StaffService^ staff=gcnew StaffService(db);
    ReportGenerator^ reports=gcnew ReportGenerator(db);
    Person^ current=nullptr;
    for(int attempt=1;attempt<=3&&current==nullptr;attempt++) {
        String^ username=Utils::ReadLine("Username: ");
        String^ password=Utils::ReadLine("Password: ");
        current=auth->Login(username,password);
        if(current==nullptr) Console::WriteLine("Login failed or the account is inactive. Attempts left: {0}",3-attempt);
    }
    if(current!=nullptr) {
        // Service objects receive the logged-in identity and enforce role access.
        academic->SetCurrentUser(current); finance->SetCurrentUser(current); staff->SetCurrentUser(current);
        reports->SetCurrentUser(current);
        if(current->GetRole()=="Student") ShowStudentMenu(safe_cast<Student^>(current),db,academic,finance,reports);
        else if(current->GetRole()=="Faculty") ShowFacultyMenu(safe_cast<Faculty^>(current),academic,reports);
        else if(current->GetRole()=="Admin") ShowAdminMenu(safe_cast<Admin^>(current),finance,staff,reports);
        auth->Logout();
    }
    db->Disconnect();
    return 0;
}
