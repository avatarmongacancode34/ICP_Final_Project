#pragma once

#include "../core/DatabaseManager.h"

namespace UARMS {

public ref class ReportGenerator {
private:
    DatabaseManager^ db;

public:
    ReportGenerator(DatabaseManager^ dbManager);

    System::String^ GenerateStudentTranscript(int studentId);
    System::String^ GenerateCourseRoster(int courseId, int semesterId);
    System::String^ GenerateFeeSummaryReport(int semesterId);
};

}

