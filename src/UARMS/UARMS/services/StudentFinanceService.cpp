#include "StudentFinanceService.h"

using namespace System::Collections::Generic;

namespace UARMS {

StudentFinanceService::StudentFinanceService(DatabaseManager^ dbManager) {
    db = dbManager;
}

bool StudentFinanceService::RegisterStudent(Student^ student) {
    // TODO: Insert Person and Student records inside a transaction
    (void)student;
    return false;
}

bool StudentFinanceService::CreateFee(Fee^ fee) {
    // TODO: Insert a Fee record for a student and semester
    (void)fee;
    return false;
}

bool StudentFinanceService::RecordPayment(Payment^ payment) {
    // TODO: Insert a Payment record and update Fee amount_paid/payment_status
    (void)payment;
    return false;
}

List<Fee^>^ StudentFinanceService::GetFeesByStudent(int studentId) {
    // TODO: Query Fee records for the specified student
    (void)studentId;
    return gcnew List<Fee^>();
}

double StudentFinanceService::GetOutstandingBalance(int studentId) {
    // TODO: Sum remaining fee balances for the specified student
    (void)studentId;
    return 0.0;
}

}

