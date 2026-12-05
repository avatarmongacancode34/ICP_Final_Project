#pragma once

using namespace System;

namespace UARMS {

    public ref class Program {
    private:
        int program_id;
        int department_id;
        String^ program_name;
        String^ program_code;
        String^ degree_type;
        int duration_years;
        int total_credits_required;

    public:
        Program() {
            program_id = 0;
            department_id = 0;
            program_name = "";
            program_code = "";
            degree_type = "";
            duration_years = 4;
            total_credits_required = 120;
        }

        property int ProgramId { int get() { return program_id; } void set(int v) { program_id = v; } }
        property int DepartmentId { int get() { return department_id; } void set(int v) { department_id = v; } }
        property String^ ProgramName { String^ get() { return program_name; } void set(String^ v) { program_name = v; } }
        property String^ ProgramCode { String^ get() { return program_code; } void set(String^ v) { program_code = v; } }
        property String^ DegreeType { String^ get() { return degree_type; } void set(String^ v) { degree_type = v; } }
        property int DurationYears { int get() { return duration_years; } void set(int v) { duration_years = v; } }
        property int TotalCreditsRequired { int get() { return total_credits_required; } void set(int v) { total_credits_required = v; } }
    };

}

