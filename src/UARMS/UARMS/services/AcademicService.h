#pragma once

#include "../core/DatabaseManager.h"
#include "../models/AcademicModels.h"
#include "../core/Person.h"

namespace UARMS {

public ref class AcademicService {
private:
    DatabaseManager^ db;
    Person^ currentUser;

public:
    AcademicService(DatabaseManager^ dbManager);
    void SetCurrentUser(Person^ user);

    bool EnrollStudent(int studentId, int courseId, int semesterId);
    bool DropEnrollment(int enrollmentId);
    bool RecordGrade(Grade^ grade);
    System::Collections::Generic::List<Course^>^ GetCoursesByDepartment(int departmentId);
    double CalculateCGPA(int studentId);
};

}

