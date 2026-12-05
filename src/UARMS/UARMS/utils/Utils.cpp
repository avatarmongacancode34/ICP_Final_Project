#include "Utils.h"

using namespace System;
using namespace System::Security::Cryptography;
using namespace System::Text;

namespace UARMS {

String^ Utils::HashPassword(String^ plainText) {
    // TODO: Add per-user salt before hashing if required by security design
    if (String::IsNullOrEmpty(plainText)) {
        return String::Empty;
    }

    SHA256^ sha256 = SHA256::Create();
    array<Byte>^ inputBytes = Encoding::UTF8->GetBytes(plainText);
    array<Byte>^ hashBytes = sha256->ComputeHash(inputBytes);

    StringBuilder^ sb = gcnew StringBuilder();
    for each (Byte b in hashBytes) {
        sb->Append(b.ToString("x2"));
    }
    return sb->ToString();
}

bool Utils::VerifyPasswordHash(String^ plainText, String^ storedHash) {
    // TODO: Compare hashed password with storedHash from database
    if (String::IsNullOrEmpty(storedHash)) {
        return false;
    }
    return String::Equals(HashPassword(plainText), storedHash, StringComparison::OrdinalIgnoreCase);
}

bool Utils::IsNonEmpty(String^ value) {
    return !String::IsNullOrWhiteSpace(value);
}

bool Utils::IsValidEmail(String^ email) {
    // TODO: Add stricter email format validation if needed
    return !String::IsNullOrWhiteSpace(email) && email->Contains("@") && email->Contains(".");
}

bool Utils::IsScoreInRange(double score, double minVal, double maxVal) {
    return score >= minVal && score <= maxVal;
}

int Utils::ReadInt(String^ prompt) {
    int value;
    while (true) {
        Console::Write(prompt);
        if (Int32::TryParse(Console::ReadLine(), value)) return value;
        Console::WriteLine("Enter a whole number.");
    }
}

String^ Utils::ReadLine(String^ prompt) { Console::Write(prompt); return Console::ReadLine(); }
void Utils::Pause() { Console::WriteLine("Press Enter to continue."); Console::ReadLine(); }
void Utils::PrintSeparator() { Console::WriteLine("------------------------------------------------------------"); }

}

