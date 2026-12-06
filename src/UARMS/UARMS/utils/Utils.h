#pragma once

namespace UARMS {

public ref class Utils abstract sealed {
private:
    static System::String^ BytesToHex(cli::array<System::Byte>^ bytes) {
        System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder(bytes->Length * 2);
        for (int i = 0; i < bytes->Length; i++) {
            sb->Append(bytes[i].ToString("x2"));
        }
        return sb->ToString();
    }

    static System::String^ ComputeSha256Hex(System::String^ input) {
        System::Security::Cryptography::SHA256^ sha256 = System::Security::Cryptography::SHA256::Create();
        try {
            cli::array<System::Byte>^ inputBytes = System::Text::Encoding::UTF8->GetBytes(input);
            cli::array<System::Byte>^ hashBytes = sha256->ComputeHash(inputBytes);
            return BytesToHex(hashBytes);
        }
        finally {
            delete sha256;
        }
    }

public:
    static System::String^ HashPassword(System::String^ plain) {
        if (System::String::IsNullOrEmpty(plain)) {
            return System::String::Empty;
        }

        cli::array<System::Byte>^ saltBytes = gcnew cli::array<System::Byte>(16);
        System::Security::Cryptography::RandomNumberGenerator^ rng =
            System::Security::Cryptography::RandomNumberGenerator::Create();
        try {
            rng->GetBytes(saltBytes);
        }
        finally {
            delete rng;
        }

        System::String^ salt = BytesToHex(saltBytes);
        System::String^ hash = ComputeSha256Hex(salt + plain);
        return salt + ":" + hash;
    }

    static bool VerifyPassword(System::String^ plain, System::String^ storedHash) {
        if (System::String::IsNullOrEmpty(plain) || System::String::IsNullOrEmpty(storedHash)) {
            return false;
        }

        int sepIndex = storedHash->IndexOf(':');
        if (sepIndex <= 0 || sepIndex >= storedHash->Length - 1) {
            return false;
        }

        System::String^ salt = storedHash->Substring(0, sepIndex);
        System::String^ expectedHash = storedHash->Substring(sepIndex + 1)->ToLowerInvariant();
        System::String^ computedHash = ComputeSha256Hex(salt + plain);

        if (computedHash->Length != expectedHash->Length) {
            return false;
        }

        int diff = 0;
        for (int i = 0; i < computedHash->Length; i++) {
            diff |= (computedHash[i] ^ expectedHash[i]);
        }
        return diff == 0;
    }

    static bool VerifyPasswordHash(System::String^ plainText, System::String^ storedHash) {
        return VerifyPassword(plainText, storedHash);
    }

    static bool IsNonEmpty(System::String^ value) {
        return !System::String::IsNullOrWhiteSpace(value);
    }

    static bool IsValidEmail(System::String^ email) {
        if (System::String::IsNullOrWhiteSpace(email)) {
            return false;
        }

        System::String^ trimmed = email->Trim();
        if (trimmed->Contains(" ") || trimmed->Contains("\t") ||
            trimmed->Contains("\r") || trimmed->Contains("\n")) {
            return false;
        }

        int atIndex = trimmed->IndexOf('@');
        if (atIndex <= 0 || atIndex != trimmed->LastIndexOf('@')) {
            return false;
        }

        int dotIndex = trimmed->IndexOf('.', atIndex + 1);
        if (dotIndex <= atIndex + 1 || trimmed->EndsWith(".")) {
            return false;
        }

        return true;
    }

    static bool IsScoreInRange(double score, double minVal, double maxVal) {
        return score >= minVal && score <= maxVal;
    }

    static bool HasSelectedValue(System::Windows::Forms::ComboBox^ combo) {
        return combo != nullptr &&
            combo->SelectedIndex >= 0 &&
            combo->SelectedValue != nullptr &&
            combo->SelectedValue != System::DBNull::Value &&
            dynamic_cast<System::Data::DataRowView^>(combo->SelectedValue) == nullptr;
    }

    static void ShowDatabaseError(
        System::Exception^ ex,
        System::String^ fallbackMessage,
        System::String^ duplicateMessage,
        System::String^ referenceMessage)
    {
        MySql::Data::MySqlClient::MySqlException^ sqlEx =
            dynamic_cast<MySql::Data::MySqlClient::MySqlException^>(ex);

        if (sqlEx != nullptr) {
            if (sqlEx->Number == 1062) {
                System::String^ msg = System::String::IsNullOrEmpty(duplicateMessage)
                    ? "A record with that unique value already exists."
                    : duplicateMessage;
                System::Windows::Forms::MessageBox::Show(msg, "Duplicate Record",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Warning);
                return;
            }
            if (sqlEx->Number == 1451) {
                System::String^ msg = System::String::IsNullOrEmpty(referenceMessage)
                    ? "This record cannot be deleted or modified because related records exist."
                    : referenceMessage;
                System::Windows::Forms::MessageBox::Show(msg, "Action Restricted",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Warning);
                return;
            }
            if (sqlEx->Number == 1042 || sqlEx->Number == 0) {
                System::Windows::Forms::MessageBox::Show(
                    "Unable to connect to the database server. Please check the connection and try again.",
                    "Connection Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error);
                return;
            }
        }

        System::Windows::Forms::MessageBox::Show(fallbackMessage, "Error",
            System::Windows::Forms::MessageBoxButtons::OK,
            System::Windows::Forms::MessageBoxIcon::Error);
    }

    static void ShowDatabaseError(System::Exception^ ex, System::String^ fallbackMessage) {
        ShowDatabaseError(ex, fallbackMessage, nullptr, nullptr);
    }
};

}

