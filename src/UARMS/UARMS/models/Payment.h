#pragma once

using namespace System;

namespace UARMS {

    public ref class Payment {
    private:
        int payment_id;
        int fee_id;
        int admin_id;
        double amount;
        DateTime payment_date;
        String^ payment_method;
        String^ receipt_number;

    public:
        Payment() {
            payment_id = 0;
            fee_id = 0;
            admin_id = 0;
            amount = 0.0;
            payment_date = DateTime::MinValue;
            payment_method = "";
            receipt_number = "";
        }

        property int PaymentId { int get() { return payment_id; } void set(int v) { payment_id = v; } }
        property int FeeId { int get() { return fee_id; } void set(int v) { fee_id = v; } }
        property int AdminId { int get() { return admin_id; } void set(int v) { admin_id = v; } }
        property double Amount { double get() { return amount; } void set(double v) { amount = v; } }
        property DateTime PaymentDate { DateTime get() { return payment_date; } void set(DateTime v) { payment_date = v; } }
        property String^ PaymentMethod { String^ get() { return payment_method; } void set(String^ v) { payment_method = v; } }
        property String^ ReceiptNumber { String^ get() { return receipt_number; } void set(String^ v) { receipt_number = v; } }
    };

}

