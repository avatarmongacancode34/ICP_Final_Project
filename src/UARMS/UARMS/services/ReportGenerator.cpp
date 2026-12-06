#include "ReportGenerator.h"

using namespace System;

namespace UARMS {

ReportGenerator::ReportGenerator(DatabaseManager^ dbManager) {
    db = dbManager;
}

String^ ReportGenerator::GenerateStudentTranscript(int studentId) {
    // TODO: Query student enrollments and grades and format transcript report
    (void)studentId;
    return String::Empty;
}

String^ ReportGenerator::GenerateCourseRoster(int courseId, int semesterId) {
    // TODO: Query enrolled students for the course and format roster report
    (void)courseId;
    (void)semesterId;
    return String::Empty;
}

String^ ReportGenerator::GenerateFeeSummaryReport(int semesterId) {
    // TODO: Query semester fee totals and balances and format summary report
    (void)semesterId;
    return String::Empty;
}

}

