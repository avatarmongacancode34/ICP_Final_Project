#pragma once

#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "models/Admin.h"
#include "utils/Utils.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmPayments : public System::Windows::Forms::Form
	{
	private:
		int loggedInAdminId;
		int selectedFeeId;
		double selectedBalance;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmPayments(void)
		{
			InitializeComponent();
			loggedInAdminId = 0;
			selectedFeeId = 0;
			selectedBalance = 0.0;
		}

		frmPayments(Person^ user)
		{
			InitializeComponent();
			selectedFeeId = 0;
			selectedBalance = 0.0;
			Admin^ admin = dynamic_cast<Admin^>(user);
			loggedInAdminId = (admin != nullptr) ? admin->AdminId : 0;
		}

	protected:
		~frmPayments()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// Search controls
		System::Windows::Forms::Label^ lblSearch;
		System::Windows::Forms::TextBox^ txtSearch;
		System::Windows::Forms::Button^ btnSearch;
		System::Windows::Forms::Button^ btnRefresh;

		// Grids
		System::Windows::Forms::Label^ lblFeesGrid;
		System::Windows::Forms::DataGridView^ dgvFees;
		System::Windows::Forms::Label^ lblPaymentsGrid;
		System::Windows::Forms::DataGridView^ dgvPayments;

		// Payment entry controls
		System::Windows::Forms::Label^ lblSelectedFee;
		System::Windows::Forms::TextBox^ txtSelectedFee;
		System::Windows::Forms::Label^ lblBalance;
		System::Windows::Forms::TextBox^ txtBalance;
		System::Windows::Forms::Label^ lblAmount;
		System::Windows::Forms::NumericUpDown^ numAmount;
		System::Windows::Forms::Label^ lblPaymentDate;
		System::Windows::Forms::DateTimePicker^ dtpPaymentDate;
		System::Windows::Forms::Label^ lblPaymentMethod;
		System::Windows::Forms::ComboBox^ cmbPaymentMethod;
		System::Windows::Forms::Label^ lblReceiptNumber;
		System::Windows::Forms::TextBox^ txtReceiptNumber;

		System::Windows::Forms::Button^ btnRecordPayment;
		System::Windows::Forms::Button^ btnClear;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());

			this->lblFeesGrid = (gcnew System::Windows::Forms::Label());
			this->dgvFees = (gcnew System::Windows::Forms::DataGridView());
			this->lblPaymentsGrid = (gcnew System::Windows::Forms::Label());
			this->dgvPayments = (gcnew System::Windows::Forms::DataGridView());

			this->lblSelectedFee = (gcnew System::Windows::Forms::Label());
			this->txtSelectedFee = (gcnew System::Windows::Forms::TextBox());
			this->lblBalance = (gcnew System::Windows::Forms::Label());
			this->txtBalance = (gcnew System::Windows::Forms::TextBox());
			this->lblAmount = (gcnew System::Windows::Forms::Label());
			this->numAmount = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblPaymentDate = (gcnew System::Windows::Forms::Label());
			this->dtpPaymentDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblPaymentMethod = (gcnew System::Windows::Forms::Label());
			this->cmbPaymentMethod = (gcnew System::Windows::Forms::ComboBox());
			this->lblReceiptNumber = (gcnew System::Windows::Forms::Label());
			this->txtReceiptNumber = (gcnew System::Windows::Forms::TextBox());

			this->btnRecordPayment = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numAmount))->BeginInit();
			this->SuspendLayout();

			// Search Bar
			this->lblSearch->AutoSize = true;
			this->lblSearch->Location = System::Drawing::Point(15, 18);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Text = L"Search:";

			this->txtSearch->Location = System::Drawing::Point(75, 15);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(260, 26);
			this->txtSearch->TabIndex = 0;

			this->btnSearch->Location = System::Drawing::Point(345, 14);
			this->btnSearch->Name = L"btnSearch";
			this->btnSearch->Size = System::Drawing::Size(90, 28);
			this->btnSearch->TabIndex = 1;
			this->btnSearch->Text = L"Search";
			this->btnSearch->UseVisualStyleBackColor = true;
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmPayments::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmPayments::btnRefresh_Click);

			// Fees Grid (Select a fee to pay)
			this->lblFeesGrid->AutoSize = true;
			this->lblFeesGrid->Location = System::Drawing::Point(15, 50);
			this->lblFeesGrid->Name = L"lblFeesGrid";
			this->lblFeesGrid->Text = L"1. Select a Student Fee:";

			this->dgvFees->AllowUserToAddRows = false;
			this->dgvFees->AllowUserToDeleteRows = false;
			this->dgvFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvFees->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvFees->Location = System::Drawing::Point(15, 74);
			this->dgvFees->MultiSelect = false;
			this->dgvFees->Name = L"dgvFees";
			this->dgvFees->ReadOnly = true;
			this->dgvFees->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvFees->Size = System::Drawing::Size(600, 235);
			this->dgvFees->TabIndex = 3;
			this->dgvFees->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmPayments::dgvFees_CellClick);

			// Payments Grid (Recent payments)
			this->lblPaymentsGrid->AutoSize = true;
			this->lblPaymentsGrid->Location = System::Drawing::Point(15, 322);
			this->lblPaymentsGrid->Name = L"lblPaymentsGrid";
			this->lblPaymentsGrid->Text = L"Recorded Payments:";

			this->dgvPayments->AllowUserToAddRows = false;
			this->dgvPayments->AllowUserToDeleteRows = false;
			this->dgvPayments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvPayments->Location = System::Drawing::Point(15, 346);
			this->dgvPayments->MultiSelect = false;
			this->dgvPayments->Name = L"dgvPayments";
			this->dgvPayments->ReadOnly = true;
			this->dgvPayments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvPayments->Size = System::Drawing::Size(600, 250);
			this->dgvPayments->TabIndex = 4;

			// Payment Inputs
			this->lblSelectedFee->AutoSize = true;
			this->lblSelectedFee->Location = System::Drawing::Point(630, 78);
			this->lblSelectedFee->Name = L"lblSelectedFee";
			this->lblSelectedFee->Text = L"Selected Fee:";

			this->txtSelectedFee->Location = System::Drawing::Point(755, 75);
			this->txtSelectedFee->Name = L"txtSelectedFee";
			this->txtSelectedFee->ReadOnly = true;
			this->txtSelectedFee->Size = System::Drawing::Size(245, 26);
			this->txtSelectedFee->TabIndex = 5;

			this->lblBalance->AutoSize = true;
			this->lblBalance->Location = System::Drawing::Point(630, 118);
			this->lblBalance->Name = L"lblBalance";
			this->lblBalance->Text = L"Balance Due:";

			this->txtBalance->Location = System::Drawing::Point(755, 115);
			this->txtBalance->Name = L"txtBalance";
			this->txtBalance->ReadOnly = true;
			this->txtBalance->Size = System::Drawing::Size(245, 26);
			this->txtBalance->TabIndex = 6;

			this->lblAmount->AutoSize = true;
			this->lblAmount->Location = System::Drawing::Point(630, 158);
			this->lblAmount->Name = L"lblAmount";
			this->lblAmount->Text = L"Payment Amt:";

			this->numAmount->DecimalPlaces = 2;
			this->numAmount->Location = System::Drawing::Point(755, 155);
			this->numAmount->Maximum = System::Decimal(1000000);
			this->numAmount->Minimum = System::Decimal(1);
			this->numAmount->Name = L"numAmount";
			this->numAmount->Size = System::Drawing::Size(245, 26);
			this->numAmount->TabIndex = 7;
			this->numAmount->Value = System::Decimal(100);

			this->lblPaymentDate->AutoSize = true;
			this->lblPaymentDate->Location = System::Drawing::Point(630, 198);
			this->lblPaymentDate->Name = L"lblPaymentDate";
			this->lblPaymentDate->Text = L"Payment Date:";

			this->dtpPaymentDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpPaymentDate->Location = System::Drawing::Point(755, 195);
			this->dtpPaymentDate->Name = L"dtpPaymentDate";
			this->dtpPaymentDate->Size = System::Drawing::Size(245, 26);
			this->dtpPaymentDate->TabIndex = 8;

			this->lblPaymentMethod->AutoSize = true;
			this->lblPaymentMethod->Location = System::Drawing::Point(630, 238);
			this->lblPaymentMethod->Name = L"lblPaymentMethod";
			this->lblPaymentMethod->Text = L"Method:";

			this->cmbPaymentMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbPaymentMethod->Items->AddRange(gcnew cli::array<System::Object^>(5) {
				L"Bank Transfer", L"Mobile Money", L"Cash", L"Card", L"Cheque"
			});
			this->cmbPaymentMethod->Location = System::Drawing::Point(755, 235);
			this->cmbPaymentMethod->Name = L"cmbPaymentMethod";
			this->cmbPaymentMethod->Size = System::Drawing::Size(245, 28);
			this->cmbPaymentMethod->TabIndex = 9;

			this->lblReceiptNumber->AutoSize = true;
			this->lblReceiptNumber->Location = System::Drawing::Point(630, 278);
			this->lblReceiptNumber->Name = L"lblReceiptNumber";
			this->lblReceiptNumber->Text = L"Receipt No.:";

			this->txtReceiptNumber->Location = System::Drawing::Point(755, 275);
			this->txtReceiptNumber->Name = L"txtReceiptNumber";
			this->txtReceiptNumber->Size = System::Drawing::Size(245, 26);
			this->txtReceiptNumber->TabIndex = 10;

			// Action Buttons
			this->btnRecordPayment->Location = System::Drawing::Point(630, 330);
			this->btnRecordPayment->Name = L"btnRecordPayment";
			this->btnRecordPayment->Size = System::Drawing::Size(180, 36);
			this->btnRecordPayment->TabIndex = 11;
			this->btnRecordPayment->Text = L"Record Payment";
			this->btnRecordPayment->UseVisualStyleBackColor = true;
			this->btnRecordPayment->Click += gcnew System::EventHandler(this, &frmPayments::btnRecordPayment_Click);

			this->btnClear->Location = System::Drawing::Point(820, 330);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(180, 36);
			this->btnClear->TabIndex = 12;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmPayments::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1020, 615);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnRecordPayment);
			this->Controls->Add(this->txtReceiptNumber);
			this->Controls->Add(this->lblReceiptNumber);
			this->Controls->Add(this->cmbPaymentMethod);
			this->Controls->Add(this->lblPaymentMethod);
			this->Controls->Add(this->dtpPaymentDate);
			this->Controls->Add(this->lblPaymentDate);
			this->Controls->Add(this->numAmount);
			this->Controls->Add(this->lblAmount);
			this->Controls->Add(this->txtBalance);
			this->Controls->Add(this->lblBalance);
			this->Controls->Add(this->txtSelectedFee);
			this->Controls->Add(this->lblSelectedFee);
			this->Controls->Add(this->dgvPayments);
			this->Controls->Add(this->lblPaymentsGrid);
			this->Controls->Add(this->dgvFees);
			this->Controls->Add(this->lblFeesGrid);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmPayments";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Record Student Payments";
			this->Load += gcnew System::EventHandler(this, &frmPayments::frmPayments_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numAmount))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadFees(String^ searchTerm) {
			String^ query =
				"SELECT f.fee_id, CONCAT(p.first_name, ' ', p.last_name) AS student_name, "
				"CONCAT(sem.academic_year, ' ', sem.semester_name) AS semester, "
				"f.fee_type, f.amount_due, f.amount_paid, "
				"(f.amount_due - f.amount_paid) AS balance, f.payment_status "
				"FROM fee f "
				"INNER JOIN student s ON f.student_id = s.student_id "
				"INNER JOIN person p ON s.person_id = p.person_id "
				"INNER JOIN semester sem ON f.semester_id = sem.semester_id "
				"WHERE (@search = '' OR p.first_name LIKE @like OR p.last_name LIKE @like "
				"OR f.fee_type LIKE @like OR f.payment_status LIKE @like) "
				"ORDER BY f.fee_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			dgvFees->DataSource = DatabaseManager::ExecuteQuery(cmd);
		}

		void LoadPayments(String^ searchTerm) {
			String^ query =
				"SELECT pay.payment_id, pay.fee_id, pay.receipt_number, "
				"CONCAT(sp.first_name, ' ', sp.last_name) AS student_name, "
				"f.fee_type, pay.amount, pay.payment_date, pay.payment_method, "
				"CONCAT(ap.first_name, ' ', ap.last_name) AS recorded_by "
				"FROM payment pay "
				"INNER JOIN fee f ON pay.fee_id = f.fee_id "
				"INNER JOIN student s ON f.student_id = s.student_id "
				"INNER JOIN person sp ON s.person_id = sp.person_id "
				"INNER JOIN admin a ON pay.admin_id = a.admin_id "
				"INNER JOIN person ap ON a.person_id = ap.person_id "
				"WHERE (@search = '' OR sp.first_name LIKE @like OR sp.last_name LIKE @like "
				"OR pay.receipt_number LIKE @like OR pay.payment_method LIKE @like "
				"OR f.fee_type LIKE @like) "
				"ORDER BY pay.payment_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			dgvPayments->DataSource = DatabaseManager::ExecuteQuery(cmd);
		}

		String^ SuggestReceiptNumber() {
			return String::Format("RCPT-{0:yyyyMMdd-HHmmss}", DateTime::Now);
		}

		void ClearFields() {
			selectedFeeId = 0;
			selectedBalance = 0.0;
			txtSelectedFee->Clear();
			txtBalance->Text = "0.00";
			numAmount->Value = System::Decimal(1);
			dtpPaymentDate->Value = DateTime::Now.Date;
			if (cmbPaymentMethod->Items->Count > 0) cmbPaymentMethod->SelectedIndex = 0;
			txtReceiptNumber->Text = SuggestReceiptNumber();
		}

		System::Void frmPayments_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				ClearFields();
				LoadFees("");
				LoadPayments("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load payment records. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				String^ term = txtSearch->Text->Trim();
				LoadFees(term);
				LoadPayments(term);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search payment records. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadFees("");
				LoadPayments("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh payment records. Please try again.");
			}
		}

		System::Void dgvFees_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvFees->Rows[e->RowIndex];
			selectedFeeId = Convert::ToInt32(row->Cells["fee_id"]->Value);
			String^ stuName = row->Cells["student_name"]->Value->ToString();
			String^ feeType = row->Cells["fee_type"]->Value->ToString();
			selectedBalance = Convert::ToDouble(row->Cells["balance"]->Value);

			txtSelectedFee->Text = String::Format("#{0} - {1} ({2})", selectedFeeId, stuName, feeType);
			txtBalance->Text = selectedBalance.ToString("F2");

			if (selectedBalance >= 1.0 && selectedBalance <= 1000000.0) {
				numAmount->Value = Convert::ToDecimal(selectedBalance);
			}
			else {
				numAmount->Value = System::Decimal(1);
			}
			txtReceiptNumber->Text = SuggestReceiptNumber();
		}

		System::Void btnRecordPayment_Click(System::Object^ sender, System::EventArgs^ e) {
			if (loggedInAdminId <= 0) {
				MessageBox::Show("Only logged-in Finance or Admin staff can record payments.", "Access Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				return;
			}
			if (selectedFeeId == 0) {
				MessageBox::Show("Select a student fee from the top table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (selectedBalance <= 0.0) {
				MessageBox::Show("This fee has no remaining balance to pay.", "Already Settled",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}

			double amount = Convert::ToDouble(numAmount->Value);
			if (amount <= 0.0) {
				MessageBox::Show("Payment amount must be greater than 0.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (Math::Round(amount, 2) > Math::Round(selectedBalance, 2)) {
				MessageBox::Show("Payment amount cannot exceed the remaining balance (" +
					selectedBalance.ToString("F2") + ").", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (cmbPaymentMethod->SelectedIndex < 0 || String::IsNullOrWhiteSpace(cmbPaymentMethod->Text)) {
				MessageBox::Show("Please select a payment method.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (String::IsNullOrWhiteSpace(txtReceiptNumber->Text)) {
				MessageBox::Show("Receipt Number is required.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			try {
				String^ insertSql =
					"INSERT INTO payment (fee_id, admin_id, amount, payment_date, payment_method, receipt_number) "
					"VALUES (@feeId, @adminId, @amount, @payDate, @method, @receipt)";
				MySqlCommand^ payCmd = gcnew MySqlCommand(insertSql);
				payCmd->Parameters->AddWithValue("@feeId", selectedFeeId);
				payCmd->Parameters->AddWithValue("@adminId", loggedInAdminId);
				payCmd->Parameters->AddWithValue("@amount", amount);
				payCmd->Parameters->AddWithValue("@payDate", dtpPaymentDate->Value.Date);
				payCmd->Parameters->AddWithValue("@method", cmbPaymentMethod->Text);
				payCmd->Parameters->AddWithValue("@receipt", txtReceiptNumber->Text->Trim());
				DatabaseManager::ExecuteNonQuery(payCmd);

				String^ updateFeeSql =
					"UPDATE fee "
					"SET amount_paid = (SELECT COALESCE(SUM(amount), 0) FROM payment WHERE fee_id = @feeId), "
					"payment_status = CASE "
					"WHEN (SELECT COALESCE(SUM(amount), 0) FROM payment WHERE fee_id = @feeId) >= amount_due THEN 'Paid' "
					"WHEN (SELECT COALESCE(SUM(amount), 0) FROM payment WHERE fee_id = @feeId) > 0 THEN 'Partial' "
					"ELSE 'Unpaid' END "
					"WHERE fee_id = @feeId";
				MySqlCommand^ feeCmd = gcnew MySqlCommand(updateFeeSql);
				feeCmd->Parameters->AddWithValue("@feeId", selectedFeeId);
				DatabaseManager::ExecuteNonQuery(feeCmd);

				MessageBox::Show("Payment recorded and fee balance updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				String^ term = txtSearch->Text->Trim();
				LoadFees(term);
				LoadPayments(term);
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to record the payment right now. Please try again.",
					"That receipt number already exists. Please use a unique receipt number.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while recording the payment. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
