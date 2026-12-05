#include "StaffService.h"
#include "../utils/Utils.h"

using namespace System::Collections::Generic;
using namespace System;
using namespace MySql::Data::MySqlClient;

namespace UARMS {

StaffService::StaffService(DatabaseManager^ dbManager) {
    db = dbManager;
    currentUser = nullptr;
}

void StaffService::SetCurrentUser(Person^ user) { currentUser = user; }

bool StaffService::AddFaculty(Faculty^ faculty) {
    if (currentUser==nullptr || currentUser->GetRole()!="Admin" || faculty==nullptr || !Utils::IsValidEmail(faculty->email) || !db->BeginTransaction()) return false;
    int p=db->ExecuteNonQuery("INSERT INTO person(first_name,middle_name,last_name,email,username,password_hash,user_role,account_status) VALUES(@p0,@p1,@p2,@p3,@p4,@p5,'Faculty','Active')",gcnew array<Object^>{faculty->first_name,faculty->middle_name,faculty->last_name,faculty->email,faculty->username,Utils::HashPassword(faculty->password_hash)});
    if(p<0) { db->RollbackTransaction(); return false; }
    MySqlDataReader^ r=db->ExecuteReader("SELECT LAST_INSERT_ID()"); if(r==nullptr||!r->Read()) { if(r!=nullptr) r->Close(); db->RollbackTransaction(); return false; }
    int id=Convert::ToInt32(r[0]); r->Close();
    int f=db->ExecuteNonQuery("INSERT INTO faculty(person_id,department_id,academic_rank,specialization,employment_type,employment_date,date_available,years_of_experience,highest_education,university_attended,office_location,employment_status) VALUES(@p0,@p1,@p2,@p3,@p4,@p5,@p6,@p7,@p8,@p9,@p10,@p11)",gcnew array<Object^>{id,faculty->department_id,faculty->academic_rank,faculty->specialization,faculty->employment_type,faculty->employment_date,faculty->date_available,faculty->years_of_experience,faculty->highest_education,faculty->university_attended,faculty->office_location,faculty->employment_status});
    if(f<0) { db->RollbackTransaction(); return false; } return db->CommitTransaction();
}

bool StaffService::AddAdmin(Admin^ admin) {
    if (currentUser==nullptr || currentUser->GetRole()!="Admin" || admin==nullptr || !Utils::IsValidEmail(admin->email) || !db->BeginTransaction()) return false;
    int p=db->ExecuteNonQuery("INSERT INTO person(first_name,middle_name,last_name,email,username,password_hash,user_role,account_status) VALUES(@p0,@p1,@p2,@p3,@p4,@p5,'Admin','Active')",gcnew array<Object^>{admin->first_name,admin->middle_name,admin->last_name,admin->email,admin->username,Utils::HashPassword(admin->password_hash)});
    if(p<0) { db->RollbackTransaction(); return false; }
    MySqlDataReader^ r=db->ExecuteReader("SELECT LAST_INSERT_ID()"); if(r==nullptr||!r->Read()) { if(r!=nullptr) r->Close(); db->RollbackTransaction(); return false; }
    int id=Convert::ToInt32(r[0]); r->Close();
    int a=db->ExecuteNonQuery("INSERT INTO admin(person_id,department_id,office_or_department,role_or_position,access_level,employment_type,employment_date,employment_status) VALUES(@p0,@p1,@p2,@p3,@p4,@p5,@p6,@p7)",gcnew array<Object^>{id,admin->department_id,admin->office_or_department,admin->role_or_position,admin->access_level,admin->employment_type,admin->employment_date,admin->employment_status});
    if(a<0) { db->RollbackTransaction(); return false; } return db->CommitTransaction();
}

List<Faculty^>^ StaffService::GetAllFaculty() {
    List<Faculty^>^ list=gcnew List<Faculty^>();
    if(currentUser==nullptr||currentUser->GetRole()!="Admin") return list;
    MySqlDataReader^ r=db->ExecuteReader("SELECT f.faculty_id,f.department_id,p.person_id,p.first_name,p.middle_name,p.last_name,p.email,p.username,f.academic_rank,f.specialization FROM faculty f JOIN person p ON p.person_id=f.person_id ORDER BY p.last_name LIMIT 20");
    if(r==nullptr) return list;
    while(r->Read()) { Faculty^ f=gcnew Faculty(); f->faculty_id=Convert::ToInt32(r[0]); f->department_id=Convert::ToInt32(r[1]); f->person_id=Convert::ToInt32(r[2]); f->first_name=r[3]->ToString(); f->middle_name=r[4]==DBNull::Value?String::Empty:r[4]->ToString(); f->last_name=r[5]->ToString(); f->email=r[6]->ToString(); f->username=r[7]->ToString(); f->academic_rank=r[8]->ToString(); f->specialization=r[9]->ToString(); list->Add(f); }
    r->Close(); return list;
}

bool StaffService::AssignCourseToFaculty(int facultyId, int courseId, int semesterId) {
    if(currentUser==nullptr||currentUser->GetRole()!="Admin") return false;
    return db->ExecuteNonQuery("INSERT INTO faculty_course(faculty_id,course_id,semester_id) VALUES(@p0,@p1,@p2)",gcnew array<Object^>{facultyId,courseId,semesterId})>0;
}

}

