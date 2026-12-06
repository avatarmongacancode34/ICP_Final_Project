#pragma once

#include "../core/DatabaseManager.h"
#include "../models/AcademicModels.h"

namespace UARMS {

public ref class AcademicService {
private:
    DatabaseManager^ db;

public:
    AcademicService(DatabaseManager^ dbManager);

    bool EnrollStudent(int studentId, int courseId, int semesterId);
    bool DropEnrollment(int enrollmentId);
    bool RecordGrade(Grade^ grade);
    System::Collections::Generic::List<Course^>^ GetCoursesByDepartment(int departmentId);
    double CalculateCGPA(int studentId);
};

}

