#pragma once

using namespace System;

namespace UARMS {

    public ref class Fee {
    private:
        int fee_id;
        int student_id;
        int semester_id;
        String^ fee_type;
        double amount_due;
        double amount_paid;
        DateTime due_date;
        String^ payment_status;

    public:
        Fee() {
            fee_id = 0;
            student_id = 0;
            semester_id = 0;
            fee_type = "";
            amount_due = 0.0;
            amount_paid = 0.0;
            due_date = DateTime::MinValue;
            payment_status = "Unpaid";
        }

        property int FeeId { int get() { return fee_id; } void set(int v) { fee_id = v; } }
        property int StudentId { int get() { return student_id; } void set(int v) { student_id = v; } }
        property int SemesterId { int get() { return semester_id; } void set(int v) { semester_id = v; } }
        property String^ FeeType { String^ get() { return fee_type; } void set(String^ v) { fee_type = v; } }
        property double AmountDue { double get() { return amount_due; } void set(double v) { amount_due = v; } }
        property double AmountPaid { double get() { return amount_paid; } void set(double v) { amount_paid = v; } }
        property DateTime DueDate { DateTime get() { return due_date; } void set(DateTime v) { due_date = v; } }
        property String^ PaymentStatus { String^ get() { return payment_status; } void set(String^ v) { payment_status = v; } }

        double getBalance() {
            return amount_due - amount_paid;
        }
    };

}

