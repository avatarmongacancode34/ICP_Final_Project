#include "StudentFinanceService.h"
#include "../models/Admin.h"
#include "../utils/Utils.h"

using namespace System::Collections::Generic;
using namespace System;
using namespace MySql::Data::MySqlClient;

namespace UARMS {

StudentFinanceService::StudentFinanceService(DatabaseManager^ dbManager) {
    db = dbManager;
    currentUser = nullptr;
}

void StudentFinanceService::SetCurrentUser(Person^ user) { currentUser = user; }

bool StudentFinanceService::RegisterStudent(Student^ student) {
    if (currentUser == nullptr || currentUser->GetRole() != "Admin" || student == nullptr || !Utils::IsValidEmail(student->email)) return false;
    if (!db->BeginTransaction()) return false;
    int p = db->ExecuteNonQuery("INSERT INTO person(first_name,middle_name,last_name,date_of_birth,gender,nationality,email,phone,username,password_hash,user_role,account_status) VALUES(@p0,@p1,@p2,@p3,@p4,@p5,@p6,@p7,@p8,@p9,'Student','Active')", gcnew array<Object^>{ student->first_name, student->middle_name, student->last_name, student->date_of_birth, student->gender, student->nationality, student->email, student->phone, student->username, Utils::HashPassword(student->password_hash) });
    if (p < 0) { db->RollbackTransaction(); return false; }
    MySqlDataReader^ r = db->ExecuteReader("SELECT LAST_INSERT_ID()");
    if (r == nullptr || !r->Read()) { if (r != nullptr) r->Close(); db->RollbackTransaction(); return false; }
    int personId = Convert::ToInt32(r[0]); r->Close();
    int s = db->ExecuteNonQuery("INSERT INTO student(person_id,program_id,admission_date,expected_graduation_year,academic_level,enrollment_status,previous_school,entry_qualification,guardian_name,guardian_phone,financial_aid_status) VALUES(@p0,@p1,@p2,@p3,@p4,'Active',@p5,@p6,@p7,@p8,@p9)", gcnew array<Object^>{ personId, student->program_id, student->admission_date, student->expected_graduation_year, student->academic_level, student->previous_school, student->entry_qualification, student->guardian_name, student->guardian_phone, student->financial_aid_status });
    if (s < 0) { db->RollbackTransaction(); return false; }
    return db->CommitTransaction();
}

bool StudentFinanceService::CreateFee(Fee^ fee) {
    if (currentUser == nullptr || currentUser->GetRole() != "Admin" || fee == nullptr || fee->amount_due < 0) return false;
    return db->ExecuteNonQuery("INSERT INTO fee(student_id,semester_id,fee_type,amount_due,amount_paid,due_date,payment_status) VALUES(@p0,@p1,@p2,@p3,@p4,@p5,@p6)", gcnew array<Object^>{ fee->student_id, fee->semester_id, fee->fee_type, fee->amount_due, fee->amount_paid, fee->due_date, fee->payment_status }) > 0;
}

bool StudentFinanceService::RecordPayment(Payment^ payment) {
    if (currentUser == nullptr || currentUser->GetRole() != "Admin" || payment == nullptr || payment->amount <= 0) return false;
    if(payment->admin_id != safe_cast<Admin^>(currentUser)->admin_id) return false;
    if (!db->BeginTransaction()) return false;
    int p = db->ExecuteNonQuery("INSERT INTO payment(fee_id,admin_id,amount,payment_date,payment_method,receipt_number) VALUES(@p0,@p1,@p2,CURDATE(),@p3,@p4)", gcnew array<Object^>{ payment->fee_id, payment->admin_id, payment->amount, payment->payment_method, payment->receipt_number });
    if (p < 0) { db->RollbackTransaction(); return false; }
    int u = db->ExecuteNonQuery("UPDATE fee SET amount_paid=amount_paid+@p0,payment_status=CASE WHEN amount_paid+@p0>=amount_due THEN 'Paid' ELSE 'Partially Paid' END WHERE fee_id=@p1 AND amount_paid+@p0<=amount_due", gcnew array<Object^>{ payment->amount, payment->fee_id });
    if (u < 1) { db->RollbackTransaction(); return false; }
    return db->CommitTransaction();
}

List<Fee^>^ StudentFinanceService::GetFeesByStudent(int studentId) {
    List<Fee^>^ list = gcnew List<Fee^>();
    if (currentUser == nullptr || (currentUser->GetRole() != "Admin" && (currentUser->GetRole() != "Student" || safe_cast<Student^>(currentUser)->student_id != studentId))) return list;
    MySqlDataReader^ r = db->ExecuteReader("SELECT fee_id,student_id,semester_id,fee_type,amount_due,amount_paid,due_date,payment_status FROM fee WHERE student_id=@p0 ORDER BY due_date", gcnew array<Object^>{ studentId });
    if (r == nullptr) return list;
    while (r->Read()) { Fee^ f=gcnew Fee(); f->fee_id=Convert::ToInt32(r[0]); f->student_id=Convert::ToInt32(r[1]); f->semester_id=Convert::ToInt32(r[2]); f->fee_type=r[3]->ToString(); f->amount_due=Convert::ToDouble(r[4]); f->amount_paid=Convert::ToDouble(r[5]); f->due_date=Convert::ToDateTime(r[6]); f->payment_status=r[7]->ToString(); list->Add(f); }
    r->Close(); return list;
}

double StudentFinanceService::GetOutstandingBalance(int studentId) {
    if (currentUser == nullptr || (currentUser->GetRole() != "Admin" && (currentUser->GetRole() != "Student" || safe_cast<Student^>(currentUser)->student_id != studentId))) return 0.0;
    MySqlDataReader^ r = db->ExecuteReader("SELECT COALESCE(SUM(amount_due-amount_paid),0) FROM fee WHERE student_id=@p0", gcnew array<Object^>{ studentId });
    if (r == nullptr || !r->Read()) { if (r != nullptr) r->Close(); return 0.0; }
    double balance=Convert::ToDouble(r[0]); r->Close(); return balance;
}

}

