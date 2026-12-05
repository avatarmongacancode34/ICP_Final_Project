#pragma once

#include "../core/DatabaseManager.h"
#include "../models/Admin.h"
#include "../models/Faculty.h"
#include "../core/Person.h"

namespace UARMS {

public ref class StaffService {
private:
    DatabaseManager^ db;
    Person^ currentUser;

public:
    StaffService(DatabaseManager^ dbManager);
    void SetCurrentUser(Person^ user);

    bool AddFaculty(Faculty^ faculty);
    bool AddAdmin(Admin^ admin);
    System::Collections::Generic::List<Faculty^>^ GetAllFaculty();
    bool AssignCourseToFaculty(int facultyId, int courseId, int semesterId);
};

}

