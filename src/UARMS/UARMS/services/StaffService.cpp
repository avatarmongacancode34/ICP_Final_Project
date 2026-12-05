#include "StaffService.h"

using namespace System::Collections::Generic;

namespace UARMS {

StaffService::StaffService(DatabaseManager^ dbManager) {
    db = dbManager;
}

bool StaffService::AddFaculty(Faculty^ faculty) {
    // TODO: Insert Person and Faculty records inside a transaction
    (void)faculty;
    return false;
}

bool StaffService::AddAdmin(Admin^ admin) {
    // TODO: Insert Person and Admin records inside a transaction
    (void)admin;
    return false;
}

List<Faculty^>^ StaffService::GetAllFaculty() {
    // TODO: Query Faculty joined with Person and populate list
    return gcnew List<Faculty^>();
}

bool StaffService::AssignCourseToFaculty(int facultyId, int courseId, int semesterId) {
    // TODO: Insert a Faculty_Course assignment record
    (void)facultyId;
    (void)courseId;
    (void)semesterId;
    return false;
}

}

