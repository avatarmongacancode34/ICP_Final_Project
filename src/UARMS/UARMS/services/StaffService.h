#pragma once

#include "../core/DatabaseManager.h"
#include "../models/Admin.h"
#include "../models/Faculty.h"

namespace UARMS {

public ref class StaffService {
private:
    DatabaseManager^ db;

public:
    StaffService(DatabaseManager^ dbManager);

    bool AddFaculty(Faculty^ faculty);
    bool AddAdmin(Admin^ admin);
    System::Collections::Generic::List<Faculty^>^ GetAllFaculty();
    bool AssignCourseToFaculty(int facultyId, int courseId, int semesterId);
};

}

