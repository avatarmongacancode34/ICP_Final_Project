#pragma once

namespace UARMS {

public ref class Utils abstract sealed {
public:
    static System::String^ HashPassword(System::String^ plainText);
    static bool VerifyPasswordHash(System::String^ plainText, System::String^ storedHash);

    static bool IsNonEmpty(System::String^ value);
    static bool IsValidEmail(System::String^ email);
    static bool IsScoreInRange(double score, double minVal, double maxVal);
    static int ReadInt(System::String^ prompt);
    static System::String^ ReadLine(System::String^ prompt);
    static void Pause();
    static void PrintSeparator();
};

}

