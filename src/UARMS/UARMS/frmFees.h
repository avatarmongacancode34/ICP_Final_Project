#pragma once

#include "core/DatabaseManager.h"
#include "utils/Utils.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmFees : public System::Windows::Forms::Form
	{
	private:
		int selectedFeeId;
		double selectedAmountPaid;

	public:
		frmFees(void)
		{
			InitializeComponent();
			selectedFeeId = 0;
			selectedAmountPaid = 0.0;
		}

	protected:
		~frmFees()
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

		// Grid
		System::Windows::Forms::DataGridView^ dgvFees;

		// Inputs
		System::Windows::Forms::Label^ lblStudent;
		System::Windows::Forms::ComboBox^ cmbStudent;
		System::Windows::Forms::Label^ lblSemester;
		System::Windows::Forms::ComboBox^ cmbSemester;
		System::Windows::Forms::Label^ lblFeeType;
		System::Windows::Forms::ComboBox^ cmbFeeType;
		System::Windows::Forms::Label^ lblAmountDue;
		System::Windows::Forms::NumericUpDown^ numAmountDue;
		System::Windows::Forms::Label^ lblAmountPaid;
		System::Windows::Forms::TextBox^ txtAmountPaid;
		System::Windows::Forms::Label^ lblDueDate;
		System::Windows::Forms::DateTimePicker^ dtpDueDate;
		System::Windows::Forms::Label^ lblPaymentStatus;
		System::Windows::Forms::ComboBox^ cmbPaymentStatus;

		// Action buttons
		System::Windows::Forms::Button^ btnAdd;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnWaive;
		System::Windows::Forms::Button^ btnClear;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->dgvFees = (gcnew System::Windows::Forms::DataGridView());

			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->cmbStudent = (gcnew System::Windows::Forms::ComboBox());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblFeeType = (gcnew System::Windows::Forms::Label());
			this->cmbFeeType = (gcnew System::Windows::Forms::ComboBox());
			this->lblAmountDue = (gcnew System::Windows::Forms::Label());
			this->numAmountDue = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblAmountPaid = (gcnew System::Windows::Forms::Label());
			this->txtAmountPaid = (gcnew System::Windows::Forms::TextBox());
			this->lblDueDate = (gcnew System::Windows::Forms::Label());
			this->dtpDueDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblPaymentStatus = (gcnew System::Windows::Forms::Label());
			this->cmbPaymentStatus = (gcnew System::Windows::Forms::ComboBox());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnWaive = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numAmountDue))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmFees::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmFees::btnRefresh_Click);

			// DataGridView
			this->dgvFees->AllowUserToAddRows = false;
			this->dgvFees->AllowUserToDeleteRows = false;
			this->dgvFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvFees->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvFees->Location = System::Drawing::Point(15, 52);
			this->dgvFees->MultiSelect = false;
			this->dgvFees->Name = L"dgvFees";
			this->dgvFees->ReadOnly = true;
			this->dgvFees->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvFees->Size = System::Drawing::Size(590, 460);
			this->dgvFees->TabIndex = 3;
			this->dgvFees->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmFees::dgvFees_CellClick);

			// Inputs
			this->lblStudent->AutoSize = true;
			this->lblStudent->Location = System::Drawing::Point(620, 58);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Text = L"Student:";

			this->cmbStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbStudent->Location = System::Drawing::Point(740, 55);
			this->cmbStudent->Name = L"cmbStudent";
			this->cmbStudent->Size = System::Drawing::Size(245, 28);
			this->cmbStudent->TabIndex = 4;

			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(620, 96);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Text = L"Semester:";

			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->Location = System::Drawing::Point(740, 93);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(245, 28);
			this->cmbSemester->TabIndex = 5;

			this->lblFeeType->AutoSize = true;
			this->lblFeeType->Location = System::Drawing::Point(620, 134);
			this->lblFeeType->Name = L"lblFeeType";
			this->lblFeeType->Text = L"Fee Type:";

			this->cmbFeeType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDown;
			this->cmbFeeType->Items->AddRange(gcnew cli::array<System::Object^>(6) {
				L"Tuition", L"Registration", L"Library", L"Lab Fee", L"Accommodation", L"Other"
			});
			this->cmbFeeType->Location = System::Drawing::Point(740, 131);
			this->cmbFeeType->Name = L"cmbFeeType";
			this->cmbFeeType->Size = System::Drawing::Size(245, 28);
			this->cmbFeeType->TabIndex = 6;

			this->lblAmountDue->AutoSize = true;
			this->lblAmountDue->Location = System::Drawing::Point(620, 174);
			this->lblAmountDue->Name = L"lblAmountDue";
			this->lblAmountDue->Text = L"Amount Due:";

			this->numAmountDue->DecimalPlaces = 2;
			this->numAmountDue->Location = System::Drawing::Point(740, 171);
			this->numAmountDue->Maximum = System::Decimal(1000000);
			this->numAmountDue->Minimum = System::Decimal(1);
			this->numAmountDue->Name = L"numAmountDue";
			this->numAmountDue->Size = System::Drawing::Size(245, 26);
			this->numAmountDue->TabIndex = 7;
			this->numAmountDue->Value = System::Decimal(1000);

			this->lblAmountPaid->AutoSize = true;
			this->lblAmountPaid->Location = System::Drawing::Point(620, 212);
			this->lblAmountPaid->Name = L"lblAmountPaid";
			this->lblAmountPaid->Text = L"Amount Paid:";

			this->txtAmountPaid->Location = System::Drawing::Point(740, 209);
			this->txtAmountPaid->Name = L"txtAmountPaid";
			this->txtAmountPaid->ReadOnly = true;
			this->txtAmountPaid->Size = System::Drawing::Size(245, 26);
			this->txtAmountPaid->TabIndex = 8;

			this->lblDueDate->AutoSize = true;
			this->lblDueDate->Location = System::Drawing::Point(620, 250);
			this->lblDueDate->Name = L"lblDueDate";
			this->lblDueDate->Text = L"Due Date:";

			this->dtpDueDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDueDate->Location = System::Drawing::Point(740, 247);
			this->dtpDueDate->Name = L"dtpDueDate";
			this->dtpDueDate->Size = System::Drawing::Size(245, 26);
			this->dtpDueDate->TabIndex = 9;

			this->lblPaymentStatus->AutoSize = true;
			this->lblPaymentStatus->Location = System::Drawing::Point(620, 288);
			this->lblPaymentStatus->Name = L"lblPaymentStatus";
			this->lblPaymentStatus->Text = L"Status:";

			this->cmbPaymentStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbPaymentStatus->Items->AddRange(gcnew cli::array<System::Object^>(4) {
				L"Unpaid", L"Partial", L"Paid", L"Waived"
			});
			this->cmbPaymentStatus->Location = System::Drawing::Point(740, 285);
			this->cmbPaymentStatus->Name = L"cmbPaymentStatus";
			this->cmbPaymentStatus->Size = System::Drawing::Size(245, 28);
			this->cmbPaymentStatus->TabIndex = 10;

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(620, 345);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(178, 34);
			this->btnAdd->TabIndex = 11;
			this->btnAdd->Text = L"Add Fee";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmFees::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(807, 345);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(178, 34);
			this->btnUpdate->TabIndex = 12;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmFees::btnUpdate_Click);

			this->btnWaive->Location = System::Drawing::Point(620, 390);
			this->btnWaive->Name = L"btnWaive";
			this->btnWaive->Size = System::Drawing::Size(178, 34);
			this->btnWaive->TabIndex = 13;
			this->btnWaive->Text = L"Waive Fee";
			this->btnWaive->UseVisualStyleBackColor = true;
			this->btnWaive->Click += gcnew System::EventHandler(this, &frmFees::btnWaive_Click);

			this->btnClear->Location = System::Drawing::Point(807, 390);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(178, 34);
			this->btnClear->TabIndex = 14;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmFees::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1005, 530);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnWaive);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->cmbPaymentStatus);
			this->Controls->Add(this->lblPaymentStatus);
			this->Controls->Add(this->dtpDueDate);
			this->Controls->Add(this->lblDueDate);
			this->Controls->Add(this->txtAmountPaid);
			this->Controls->Add(this->lblAmountPaid);
			this->Controls->Add(this->numAmountDue);
			this->Controls->Add(this->lblAmountDue);
			this->Controls->Add(this->cmbFeeType);
			this->Controls->Add(this->lblFeeType);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->cmbStudent);
			this->Controls->Add(this->lblStudent);
			this->Controls->Add(this->dgvFees);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Student Fees";
			this->Load += gcnew System::EventHandler(this, &frmFees::frmFees_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numAmountDue))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadDropdowns() {
			MySqlCommand^ stuCmd = gcnew MySqlCommand(
				"SELECT s.student_id, CONCAT(p.first_name, ' ', p.last_name, ' (', p.email, ')') AS label "
				"FROM student s "
				"INNER JOIN person p ON s.person_id = p.person_id "
				"ORDER BY p.first_name, p.last_name");
			DataTable^ stuDt = DatabaseManager::ExecuteQuery(stuCmd);
			cmbStudent->DataSource = stuDt;
			cmbStudent->DisplayMember = "label";
			cmbStudent->ValueMember = "student_id";

			MySqlCommand^ semCmd = gcnew MySqlCommand(
				"SELECT semester_id, CONCAT(academic_year, ' - ', semester_name, IF(is_current, ' (Current)', '')) AS label "
				"FROM semester ORDER BY is_current DESC, start_date DESC");
			DataTable^ semDt = DatabaseManager::ExecuteQuery(semCmd);
			cmbSemester->DataSource = semDt;
			cmbSemester->DisplayMember = "label";
			cmbSemester->ValueMember = "semester_id";
		}

		void LoadFees(String^ searchTerm) {
			String^ query =
				"SELECT f.fee_id, f.student_id, f.semester_id, "
				"CONCAT(p.first_name, ' ', p.last_name) AS student_name, p.email, "
				"CONCAT(sem.academic_year, ' ', sem.semester_name) AS semester, "
				"f.fee_type, f.amount_due, f.amount_paid, "
				"(f.amount_due - f.amount_paid) AS balance, "
				"f.due_date, f.payment_status "
				"FROM fee f "
				"INNER JOIN student s ON f.student_id = s.student_id "
				"INNER JOIN person p ON s.person_id = p.person_id "
				"INNER JOIN semester sem ON f.semester_id = sem.semester_id "
				"WHERE (@search = '' OR p.first_name LIKE @like OR p.last_name LIKE @like "
				"OR p.email LIKE @like OR f.fee_type LIKE @like "
				"OR f.payment_status LIKE @like OR sem.academic_year LIKE @like) "
				"ORDER BY f.fee_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvFees->DataSource = dt;

			if (dgvFees->Columns->Contains("student_id")) {
				dgvFees->Columns["student_id"]->Visible = false;
			}
			if (dgvFees->Columns->Contains("semester_id")) {
				dgvFees->Columns["semester_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedFeeId = 0;
			selectedAmountPaid = 0.0;
			if (cmbStudent->Items->Count > 0) cmbStudent->SelectedIndex = 0;
			if (cmbSemester->Items->Count > 0) cmbSemester->SelectedIndex = 0;
			if (cmbFeeType->Items->Count > 0) cmbFeeType->SelectedIndex = 0;
			numAmountDue->Value = System::Decimal(1000);
			txtAmountPaid->Text = "0.00";
			dtpDueDate->Value = DateTime::Now.Date.AddDays(30);
			if (cmbPaymentStatus->Items->Count > 0) cmbPaymentStatus->SelectedIndex = 0; // Unpaid
		}

		bool ValidateInputs() {
			if (!Utils::HasSelectedValue(cmbStudent) || !Utils::HasSelectedValue(cmbSemester)) {
				MessageBox::Show("Please select both a student and a semester.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (String::IsNullOrWhiteSpace(cmbFeeType->Text)) {
				MessageBox::Show("Please specify a fee type.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (Convert::ToDouble(numAmountDue->Value) <= 0.0) {
				MessageBox::Show("Fee amount due must be greater than 0.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (cmbPaymentStatus->SelectedIndex < 0) {
				MessageBox::Show("Please select a payment status.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		System::Void frmFees_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadDropdowns();
				ClearFields();
				LoadFees("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load fee records. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadFees(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search fee records. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadDropdowns();
				LoadFees("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh fee records. Please try again.");
			}
		}

		System::Void dgvFees_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvFees->Rows[e->RowIndex];
			selectedFeeId = Convert::ToInt32(row->Cells["fee_id"]->Value);
			cmbStudent->SelectedValue = Convert::ToInt32(row->Cells["student_id"]->Value);
			cmbSemester->SelectedValue = Convert::ToInt32(row->Cells["semester_id"]->Value);
			cmbFeeType->Text = row->Cells["fee_type"]->Value->ToString();

			Decimal due = Convert::ToDecimal(row->Cells["amount_due"]->Value);
			if (due >= numAmountDue->Minimum && due <= numAmountDue->Maximum) {
				numAmountDue->Value = due;
			}
			selectedAmountPaid = Convert::ToDouble(row->Cells["amount_paid"]->Value);
			txtAmountPaid->Text = selectedAmountPaid.ToString("F2");
			if (row->Cells["due_date"]->Value != DBNull::Value) {
				dtpDueDate->Value = Convert::ToDateTime(row->Cells["due_date"]->Value);
			}
			cmbPaymentStatus->Text = row->Cells["payment_status"]->Value->ToString();
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs()) return;

			try {
				String^ status = (cmbPaymentStatus->Text == "Waived") ? "Waived" : "Unpaid";
				String^ sql =
					"INSERT INTO fee (student_id, semester_id, fee_type, amount_due, amount_paid, due_date, payment_status) "
					"VALUES (@sid, @semId, @type, @due, 0.00, @dueDate, @status)";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@sid", Convert::ToInt32(cmbStudent->SelectedValue));
				cmd->Parameters->AddWithValue("@semId", Convert::ToInt32(cmbSemester->SelectedValue));
				cmd->Parameters->AddWithValue("@type", cmbFeeType->Text->Trim());
				cmd->Parameters->AddWithValue("@due", Convert::ToDouble(numAmountDue->Value));
				cmd->Parameters->AddWithValue("@dueDate", dtpDueDate->Value.Date);
				cmd->Parameters->AddWithValue("@status", status);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Fee record added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadFees("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to add the fee record right now. Please try again.");
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedFeeId == 0) {
				MessageBox::Show("Select a fee record from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!ValidateInputs()) return;

			double newDue = Convert::ToDouble(numAmountDue->Value);
			if (newDue < selectedAmountPaid) {
				MessageBox::Show("Amount Due cannot be less than the Amount Already Paid (" +
					selectedAmountPaid.ToString("F2") + ").", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			try {
				String^ status = cmbPaymentStatus->Text;
				if (status != "Waived") {
					if (selectedAmountPaid >= newDue) status = "Paid";
					else if (selectedAmountPaid > 0.0) status = "Partial";
					else status = "Unpaid";
				}

				String^ sql =
					"UPDATE fee SET student_id=@sid, semester_id=@semId, fee_type=@type, "
					"amount_due=@due, due_date=@dueDate, payment_status=@status "
					"WHERE fee_id=@id";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@sid", Convert::ToInt32(cmbStudent->SelectedValue));
				cmd->Parameters->AddWithValue("@semId", Convert::ToInt32(cmbSemester->SelectedValue));
				cmd->Parameters->AddWithValue("@type", cmbFeeType->Text->Trim());
				cmd->Parameters->AddWithValue("@due", newDue);
				cmd->Parameters->AddWithValue("@dueDate", dtpDueDate->Value.Date);
				cmd->Parameters->AddWithValue("@status", status);
				cmd->Parameters->AddWithValue("@id", selectedFeeId);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Fee record updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadFees(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the fee record right now. Please try again.");
			}
		}

		System::Void btnWaive_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedFeeId == 0) {
				MessageBox::Show("Select a fee record from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Mark this fee as Waived?", "Confirm Waive",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"UPDATE fee SET payment_status = 'Waived' WHERE fee_id = @id");
				cmd->Parameters->AddWithValue("@id", selectedFeeId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Fee marked as Waived.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadFees(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to waive the fee right now. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
