#include "DatabaseManager.h"
#if __has_include("../utils/Config.h")
#include "../utils/Config.h"
#else
// This fallback lets the project compile before local database credentials are configured.
#include "../utils/Config.example.h"
#endif

#include "../utils/Config.h"

namespace UARMS {

DatabaseManager::DatabaseManager() {
    connectionString = Config::GetConnectionString();
    connection = nullptr;
    activeTransaction = nullptr;
}

DatabaseManager::DatabaseManager(String^ connString) {
    connectionString = connString;
    connection = nullptr;
    activeTransaction = nullptr;
}

DatabaseManager::~DatabaseManager() {
    Disconnect();
}

bool DatabaseManager::Connect() {
    try {
        if (connectionString == nullptr || connectionString->Length == 0) return false;
        connection = gcnew MySqlConnection(connectionString);
        connection->Open();
        return true;
    }
    catch (MySqlException^) {
        Console::WriteLine("Could not connect to the database. Check Config.h and MySQL.");
        return false;
    }
}

void DatabaseManager::Disconnect() {
    if (connection != nullptr) { connection->Close(); connection->Dispose(); connection = nullptr; }
    activeTransaction = nullptr;
}

bool DatabaseManager::IsConnected() {
    return connection != nullptr && connection->State == ConnectionState::Open;
}

MySqlConnection^ DatabaseManager::GetConnection() {
    return connection;
}

int DatabaseManager::ExecuteNonQuery(String^ query) {
    return ExecuteNonQuery(query, gcnew array<Object^>(0));
}

int DatabaseManager::ExecuteNonQuery(String^ query, array<Object^>^ values) {
    try {
        if (!IsConnected()) return -1;
        MySqlCommand^ command = gcnew MySqlCommand(query, connection);
        if (activeTransaction != nullptr) command->Transaction = activeTransaction;
        for (int i = 0; i < values->Length; i++) {
            Object^ value = values[i] == nullptr ? DBNull::Value : values[i];
            command->Parameters->AddWithValue(String::Format("@p{0}", i), value);
        }
        return command->ExecuteNonQuery();
    }
    catch (MySqlException^) { Console::WriteLine("Database update failed. Check the values and related records."); return -1; }
}

MySqlDataReader^ DatabaseManager::ExecuteReader(String^ query) {
    return ExecuteReader(query, gcnew array<Object^>(0));
}

MySqlDataReader^ DatabaseManager::ExecuteReader(String^ query, array<Object^>^ values) {
    try {
        if (!IsConnected()) return nullptr;
        MySqlCommand^ command = gcnew MySqlCommand(query, connection);
        if (activeTransaction != nullptr) command->Transaction = activeTransaction;
        for (int i = 0; i < values->Length; i++) {
            Object^ value = values[i] == nullptr ? DBNull::Value : values[i];
            command->Parameters->AddWithValue(String::Format("@p{0}", i), value);
        }
        return command->ExecuteReader();
    }
    catch (MySqlException^) { Console::WriteLine("Could not read from the database."); return nullptr; }
}

bool DatabaseManager::BeginTransaction() {
    try { if (!IsConnected() || activeTransaction != nullptr) return false; activeTransaction = connection->BeginTransaction(); return true; }
    catch (MySqlException^) { Console::WriteLine("Could not start database transaction."); return false; }
}

bool DatabaseManager::CommitTransaction() {
    try { if (activeTransaction == nullptr) return false; activeTransaction->Commit(); activeTransaction = nullptr; return true; }
    catch (MySqlException^) { Console::WriteLine("Could not save database transaction."); return false; }
}

bool DatabaseManager::RollbackTransaction() {
    try { if (activeTransaction == nullptr) return false; activeTransaction->Rollback(); activeTransaction = nullptr; return true; }
    catch (MySqlException^) { Console::WriteLine("Could not undo database transaction."); activeTransaction = nullptr; return false; }
}

    int DatabaseManager::ExecuteNonQuery(MySqlCommand^ cmd) {
        MySqlConnection^ conn = GetConnection();
        try {
            cmd->Connection = conn;
            conn->Open();
            return cmd->ExecuteNonQuery();
        }
        finally {
            if (conn->State == ConnectionState::Open) {
                conn->Close();
            }
        }
    }

}
