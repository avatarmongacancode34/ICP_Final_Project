#pragma once

using namespace System;
using namespace System::Data;
using namespace MySql::Data::MySqlClient;

namespace UARMS {

    public ref class DatabaseManager {
    public:
        static MySqlConnection^ GetConnection();
        static bool TestConnection();
        static DataTable^ ExecuteQuery(MySqlCommand^ cmd);
        static int ExecuteNonQuery(MySqlCommand^ cmd);
    };

}