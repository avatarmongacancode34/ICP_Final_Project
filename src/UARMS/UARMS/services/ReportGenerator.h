#pragma once

#include "../core/DatabaseManager.h"
#include "../core/Person.h"

namespace UARMS {

public ref class ReportGenerator {
private:
    DatabaseManager^ db;
    Person^ currentUser;

public:
    ReportGenerator(DatabaseManager^ dbManager);
    void SetCurrentUser(Person^ user);

    System::String^ GenerateStudentTranscript(int studentId);
    System::String^ GenerateCourseRoster(int courseId, int semesterId);
    System::String^ GenerateFeeSummaryReport(int semesterId);
    System::String^ GenerateGraduatingList();
};

}

