#pragma once

#using <MySql.Data.dll>

using namespace System;
using namespace System::Data;
using namespace MySql::Data::MySqlClient;

    MySql::Data::MySqlClient::MySqlConnection^ GetConnection();

    int ExecuteNonQuery(System::String^ query);
    int ExecuteNonQuery(System::String^ query, array<System::Object^>^ values);
    MySql::Data::MySqlClient::MySqlDataReader^ ExecuteReader(System::String^ query);
    MySql::Data::MySqlClient::MySqlDataReader^ ExecuteReader(System::String^ query, array<System::Object^>^ values);

    bool BeginTransaction();
    bool CommitTransaction();
    bool RollbackTransaction();
};

    public ref class DatabaseManager {
    public:
        static MySqlConnection^ GetConnection();
        static bool TestConnection();
        static DataTable^ ExecuteQuery(MySqlCommand^ cmd);
        static int ExecuteNonQuery(MySqlCommand^ cmd);
    };

}
