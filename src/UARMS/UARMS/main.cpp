#include "core/DatabaseManager.h"

using namespace System;
using namespace UARMS;

[STAThread]
int main(array<String^>^ args) {
    if (DatabaseManager::TestConnection()) {
        Console::WriteLine("Database connected successfully!");
    }
    else {
        Console::WriteLine("Database connection failed.");
    }

    Console::WriteLine("Press Enter to exit...");
    Console::ReadLine();
    return 0;
}