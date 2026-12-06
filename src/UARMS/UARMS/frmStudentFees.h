#pragma once

#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "models/Student.h"
#include "utils/Utils.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmStudentFees : public System::Windows::Forms::Form
	{
	private:
		int loggedInStudentId;
		bool isLoading;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmStudentFees(void)
		{
			InitializeComponent();
			loggedInStudentId = 0;
			isLoading = false;
		}

		frmStudentFees(Person^ user)
		{
			InitializeComponent();
			isLoading = false;
			Student^ stu = dynamic_cast<Student^>(user);
			loggedInStudentId = (stu != nullptr) ? stu->StudentId : 0;
		}

	protected:
		~frmStudentFees()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Label^ lblSemester;
		System::Windows::Forms::ComboBox^ cmbSemester;
		System::Windows::Forms::Button^ btnRefresh;
		System::Windows::Forms::Button^ btnShowAllPayments;

		System::Windows::Forms::Label^ lblSummary;
		System::Windows::Forms::Label^ lblFeesTitle;
		System::Windows::Forms::DataGridView^ dgvFees;
		System::Windows::Forms::Label^ lblPaymentsTitle;
		System::Windows::Forms::DataGridView^ dgvPayments;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->btnShowAllPayments = (gcnew System::Windows::Forms::Button());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			this->lblFeesTitle = (gcnew System::Windows::Forms::Label());
			this->dgvFees = (gcnew System::Windows::Forms::DataGridView());
			this->lblPaymentsTitle = (gcnew System::Windows::Forms::Label());
			this->dgvPayments = (gcnew System::Windows::Forms::DataGridView());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->BeginInit();
			this->SuspendLayout();

			// Filter Bar
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(15, 18);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Text = L"Semester:";

			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->Location = System::Drawing::Point(95, 15);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(260, 28);
			this->cmbSemester->TabIndex = 0;
			this->cmbSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmStudentFees::cmbSemester_SelectedIndexChanged);

			this->btnRefresh->Location = System::Drawing::Point(370, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 1;
			this->btnRefresh->Text = L"Refresh";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmStudentFees::btnRefresh_Click);

			this->btnShowAllPayments->Location = System::Drawing::Point(475, 14);
			this->btnShowAllPayments->Name = L"btnShowAllPayments";
			this->btnShowAllPayments->Size = System::Drawing::Size(145, 28);
			this->btnShowAllPayments->TabIndex = 2;
			this->btnShowAllPayments->Text = L"All My Payments";
			this->btnShowAllPayments->UseVisualStyleBackColor = true;
			this->btnShowAllPayments->Click += gcnew System::EventHandler(this, &frmStudentFees::btnShowAllPayments_Click);

			// Summary
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblSummary->Location = System::Drawing::Point(15, 52);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->Text = L"Total Due: 0.00 | Total Paid: 0.00 | Outstanding Balance: 0.00";

			// Fees Grid
			this->lblFeesTitle->AutoSize = true;
			this->lblFeesTitle->Location = System::Drawing::Point(15, 82);
			this->lblFeesTitle->Name = L"lblFeesTitle";
			this->lblFeesTitle->Text = L"My Fee Statements (click a fee to filter its payments):";

			this->dgvFees->AllowUserToAddRows = false;
			this->dgvFees->AllowUserToDeleteRows = false;
			this->dgvFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvFees->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvFees->Location = System::Drawing::Point(15, 105);
			this->dgvFees->MultiSelect = false;
			this->dgvFees->Name = L"dgvFees";
			this->dgvFees->ReadOnly = true;
			this->dgvFees->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvFees->Size = System::Drawing::Size(910, 210);
			this->dgvFees->TabIndex = 3;
			this->dgvFees->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmStudentFees::dgvFees_CellClick);

			// Payments Grid
			this->lblPaymentsTitle->AutoSize = true;
			this->lblPaymentsTitle->Location = System::Drawing::Point(15, 328);
			this->lblPaymentsTitle->Name = L"lblPaymentsTitle";
			this->lblPaymentsTitle->Text = L"My Payment History:";

			this->dgvPayments->AllowUserToAddRows = false;
			this->dgvPayments->AllowUserToDeleteRows = false;
			this->dgvPayments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvPayments->Location = System::Drawing::Point(15, 351);
			this->dgvPayments->MultiSelect = false;
			this->dgvPayments->Name = L"dgvPayments";
			this->dgvPayments->ReadOnly = true;
			this->dgvPayments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvPayments->Size = System::Drawing::Size(910, 225);
			this->dgvPayments->TabIndex = 4;

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(940, 595);
			this->Controls->Add(this->dgvPayments);
			this->Controls->Add(this->lblPaymentsTitle);
			this->Controls->Add(this->dgvFees);
			this->Controls->Add(this->lblFeesTitle);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->btnShowAllPayments);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->lblSemester);
			this->Name = L"frmStudentFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"My Fees & Payment History";
			this->Load += gcnew System::EventHandler(this, &frmStudentFees::frmStudentFees_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadSemesters() {
			isLoading = true;
			try {
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT semester_id, CONCAT(academic_year, ' - ', semester_name, IF(is_current, ' (Current)', '')) AS label "
					"FROM semester ORDER BY is_current DESC, start_date DESC");
				DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);

				DataRow^ allRow = dt->NewRow();
				int allId = 0;
				allRow["semester_id"] = allId;
				allRow["label"] = "(All Semesters)";
				dt->Rows->InsertAt(allRow, 0);

				cmbSemester->DataSource = dt;
				cmbSemester->DisplayMember = "label";
				cmbSemester->ValueMember = "semester_id";
			}
			finally {
				isLoading = false;
			}
		}

		int GetSelectedSemesterId() {
			if (!Utils::HasSelectedValue(cmbSemester)) {
				return 0;
			}
			return Convert::ToInt32(cmbSemester->SelectedValue);
		}

		void LoadFees() {
			if (loggedInStudentId <= 0) return;

			int semId = GetSelectedSemesterId();
			String^ query =
				"SELECT f.fee_id, sem.academic_year, sem.semester_name, f.fee_type, "
				"f.amount_due, f.amount_paid, (f.amount_due - f.amount_paid) AS balance, "
				"f.due_date, f.payment_status "
				"FROM fee f "
				"INNER JOIN semester sem ON f.semester_id = sem.semester_id "
				"WHERE f.student_id = @sid AND (@semId = 0 OR f.semester_id = @semId) "
				"ORDER BY f.due_date DESC, f.fee_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@sid", loggedInStudentId);
			cmd->Parameters->AddWithValue("@semId", semId);

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvFees->DataSource = dt;

			double totalDue = 0.0;
			double totalPaid = 0.0;
			double totalBalance = 0.0;
			for each (DataRow ^ r in dt->Rows) {
				String^ status = r["payment_status"]->ToString();
				double due = Convert::ToDouble(r["amount_due"]);
				double paid = Convert::ToDouble(r["amount_paid"]);
				totalPaid += paid;
				if (status != "Waived") {
					totalDue += due;
					totalBalance += (due - paid);
				}
			}

			lblSummary->Text = String::Format(
				"Total Due: {0:F2} | Total Paid: {1:F2} | Outstanding Balance: {2:F2}",
				totalDue, totalPaid, totalBalance);
		}

		void LoadPayments(int filterFeeId) {
			if (loggedInStudentId <= 0) return;

			int semId = GetSelectedSemesterId();
			String^ query =
				"SELECT pay.payment_id, pay.fee_id, pay.receipt_number, "
				"CONCAT(sem.academic_year, ' ', sem.semester_name) AS semester, "
				"f.fee_type, pay.amount, pay.payment_date, pay.payment_method "
				"FROM payment pay "
				"INNER JOIN fee f ON pay.fee_id = f.fee_id "
				"INNER JOIN semester sem ON f.semester_id = sem.semester_id "
				"WHERE f.student_id = @sid "
				"AND (@semId = 0 OR f.semester_id = @semId) "
				"AND (@feeId = 0 OR pay.fee_id = @feeId) "
				"ORDER BY pay.payment_date DESC, pay.payment_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@sid", loggedInStudentId);
			cmd->Parameters->AddWithValue("@semId", semId);
			cmd->Parameters->AddWithValue("@feeId", filterFeeId);

			dgvPayments->DataSource = DatabaseManager::ExecuteQuery(cmd);
			lblPaymentsTitle->Text = (filterFeeId > 0)
				? String::Format("Payment History for Fee #{0}:", filterFeeId)
				: "My Payment History:";
		}

		System::Void frmStudentFees_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadSemesters();
				LoadFees();
				LoadPayments(0);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load fee details. Please try again.");
			}
		}

		System::Void cmbSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
			if (isLoading || this->DesignMode) return;
			try {
				LoadFees();
				LoadPayments(0);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to filter fee details. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadSemesters();
				LoadFees();
				LoadPayments(0);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh fee details. Please try again.");
			}
		}

		System::Void btnShowAllPayments_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadPayments(0);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load payments. Please try again.");
			}
		}

		System::Void dgvFees_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			try {
				int feeId = Convert::ToInt32(dgvFees->Rows[e->RowIndex]->Cells["fee_id"]->Value);
				LoadPayments(feeId);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load payments for the selected fee. Please try again.");
			}
		}
	};
}
