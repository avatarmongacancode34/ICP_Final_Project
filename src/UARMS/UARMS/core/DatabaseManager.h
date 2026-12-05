#pragma once

namespace UARMS {

public ref class DatabaseManager {
private:
    System::String^ connectionString;
    MySql::Data::MySqlClient::MySqlConnection^ connection;
    MySql::Data::MySqlClient::MySqlTransaction^ activeTransaction;

public:
    DatabaseManager();
    DatabaseManager(System::String^ connString);
    ~DatabaseManager();

    bool Connect();
    void Disconnect();
    bool IsConnected();

    MySql::Data::MySqlClient::MySqlConnection^ GetConnection();

    int ExecuteNonQuery(System::String^ query);
    int ExecuteNonQuery(System::String^ query, array<System::Object^>^ values);
    MySql::Data::MySqlClient::MySqlDataReader^ ExecuteReader(System::String^ query);
    MySql::Data::MySqlClient::MySqlDataReader^ ExecuteReader(System::String^ query, array<System::Object^>^ values);

    bool BeginTransaction();
    bool CommitTransaction();
    bool RollbackTransaction();
};

}

