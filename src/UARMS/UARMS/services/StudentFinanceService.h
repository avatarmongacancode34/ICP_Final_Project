#pragma once

#include "../core/DatabaseManager.h"
#include "../models/AcademicModels.h"
#include "../models/Student.h"

namespace UARMS {

public ref class StudentFinanceService {
private:
    DatabaseManager^ db;

public:
    StudentFinanceService(DatabaseManager^ dbManager);

    bool RegisterStudent(Student^ student);
    bool CreateFee(Fee^ fee);
    bool RecordPayment(Payment^ payment);
    System::Collections::Generic::List<Fee^>^ GetFeesByStudent(int studentId);
    double GetOutstandingBalance(int studentId);
};

}

