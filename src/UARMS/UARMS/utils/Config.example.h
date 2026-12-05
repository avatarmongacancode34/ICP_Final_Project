#pragma once

// Copy this file to Config.h (ignored by git) and fill in your local MySQL credentials.
namespace UARMS {

public ref class Config abstract sealed {
public:
    literal System::String^ DB_HOST = "127.0.0.1";
    literal int DB_PORT = 3306;
    literal System::String^ DB_NAME = "uarms_db";
    literal System::String^ DB_USER = "your_mysql_username";
    literal System::String^ DB_PASS = "your_mysql_password";

    static System::String^ GetConnectionString() {
        return System::String::Format(
            "Server={0};Port={1};Database={2};Uid={3};Pwd={4};",
            DB_HOST, DB_PORT, DB_NAME, DB_USER, DB_PASS
        );
    }
};

}

