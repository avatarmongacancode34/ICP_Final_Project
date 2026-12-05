#include "DatabaseManager.h"

using namespace System;
using namespace System::Data;
using namespace MySql::Data::MySqlClient;

namespace UARMS {

DatabaseManager::DatabaseManager() {
    // TODO: Build default connection string from utils/Config.h
    connectionString = String::Empty;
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
    // TODO: Create and open MySqlConnection using connectionString
    return false;
}

void DatabaseManager::Disconnect() {
    // TODO: Close and dispose MySqlConnection if open
    if (connection != nullptr && connection->State == ConnectionState::Open) {
        connection->Close();
    }
    activeTransaction = nullptr;
}

bool DatabaseManager::IsConnected() {
    return connection != nullptr && connection->State == ConnectionState::Open;
}

MySqlConnection^ DatabaseManager::GetConnection() {
    return connection;
}

int DatabaseManager::ExecuteNonQuery(String^ query) {
    // TODO: Run INSERT/UPDATE/DELETE command using MySqlCommand
    (void)query;
    return 0;
}

MySqlDataReader^ DatabaseManager::ExecuteReader(String^ query) {
    // TODO: Run SELECT query and return MySqlDataReader^
    (void)query;
    return nullptr;
}

bool DatabaseManager::BeginTransaction() {
    // TODO: Call connection->BeginTransaction() and store activeTransaction
    return false;
}

bool DatabaseManager::CommitTransaction() {
    // TODO: Commit activeTransaction and reset handle
    return false;
}

bool DatabaseManager::RollbackTransaction() {
    // TODO: Roll back activeTransaction and reset handle
    return false;
}

}

