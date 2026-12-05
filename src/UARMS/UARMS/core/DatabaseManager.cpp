#include "DatabaseManager.h"
#include "../utils/Config.h"

namespace UARMS {

    MySqlConnection^ DatabaseManager::GetConnection() {
        return gcnew MySqlConnection(DB_CONN_STRING);
    }

    bool DatabaseManager::TestConnection() {
        MySqlConnection^ conn = GetConnection();
        try {
            conn->Open();
            return true;
        }
        catch (Exception^) {
            return false;
        }
        finally {
            if (conn->State == ConnectionState::Open) {
                conn->Close();
            }
        }
    }

    DataTable^ DatabaseManager::ExecuteQuery(MySqlCommand^ cmd) {
        DataTable^ dt = gcnew DataTable();
        MySqlConnection^ conn = GetConnection();
        try {
            cmd->Connection = conn;
            conn->Open();
            MySqlDataAdapter^ da = gcnew MySqlDataAdapter(cmd);
            da->Fill(dt);
        }
        finally {
            if (conn->State == ConnectionState::Open) {
                conn->Close();
            }
        }
        return dt;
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