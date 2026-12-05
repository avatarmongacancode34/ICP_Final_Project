#pragma once

#include "../core/DatabaseManager.h"
#include "../models/AcademicModels.h"
#include "../models/Student.h"
#include "../core/Person.h"

namespace UARMS {

public ref class StudentFinanceService {
private:
    DatabaseManager^ db;
    Person^ currentUser;

public:
    StudentFinanceService(DatabaseManager^ dbManager);
    void SetCurrentUser(Person^ user);

    bool RegisterStudent(Student^ student);
    bool CreateFee(Fee^ fee);
    bool RecordPayment(Payment^ payment);
    System::Collections::Generic::List<Fee^>^ GetFeesByStudent(int studentId);
    double GetOutstandingBalance(int studentId);
};

}

