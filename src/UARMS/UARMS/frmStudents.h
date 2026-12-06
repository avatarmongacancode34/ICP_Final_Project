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

	public ref class frmStudents : public System::Windows::Forms::Form
	{
	private:
		int selectedPersonId;
		int selectedStudentId;

	public:
		frmStudents(void)
		{
			InitializeComponent();
			selectedPersonId = 0;
			selectedStudentId = 0;
		}

	protected:
		~frmStudents()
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
		System::Windows::Forms::DataGridView^ dgvStudents;

		// Person inputs
		System::Windows::Forms::Label^ lblFirstName;
		System::Windows::Forms::TextBox^ txtFirstName;
		System::Windows::Forms::Label^ lblLastName;
		System::Windows::Forms::TextBox^ txtLastName;
		System::Windows::Forms::Label^ lblDob;
		System::Windows::Forms::DateTimePicker^ dtpDob;
		System::Windows::Forms::Label^ lblGender;
		System::Windows::Forms::ComboBox^ cmbGender;
		System::Windows::Forms::Label^ lblNationality;
		System::Windows::Forms::TextBox^ txtNationality;
		System::Windows::Forms::Label^ lblEmail;
		System::Windows::Forms::TextBox^ txtEmail;
		System::Windows::Forms::Label^ lblPhone;
		System::Windows::Forms::TextBox^ txtPhone;
		System::Windows::Forms::Label^ lblPassword;
		System::Windows::Forms::TextBox^ txtPassword;

		// Student inputs
		System::Windows::Forms::Label^ lblProgram;
		System::Windows::Forms::ComboBox^ cmbProgram;
		System::Windows::Forms::Label^ lblAdmissionDate;
		System::Windows::Forms::DateTimePicker^ dtpAdmissionDate;
		System::Windows::Forms::Label^ lblGradYear;
		System::Windows::Forms::NumericUpDown^ numGradYear;
		System::Windows::Forms::Label^ lblAcademicLevel;
		System::Windows::Forms::ComboBox^ cmbAcademicLevel;
		System::Windows::Forms::Label^ lblEnrollmentStatus;
		System::Windows::Forms::ComboBox^ cmbEnrollmentStatus;
		System::Windows::Forms::Label^ lblCgpa;
		System::Windows::Forms::TextBox^ txtCgpa;

		// Action buttons
		System::Windows::Forms::Button^ btnAdd;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDeactivate;
		System::Windows::Forms::Button^ btnClear;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->dgvStudents = (gcnew System::Windows::Forms::DataGridView());

			this->lblFirstName = (gcnew System::Windows::Forms::Label());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->lblLastName = (gcnew System::Windows::Forms::Label());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->lblDob = (gcnew System::Windows::Forms::Label());
			this->dtpDob = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblGender = (gcnew System::Windows::Forms::Label());
			this->cmbGender = (gcnew System::Windows::Forms::ComboBox());
			this->lblNationality = (gcnew System::Windows::Forms::Label());
			this->txtNationality = (gcnew System::Windows::Forms::TextBox());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->lblPhone = (gcnew System::Windows::Forms::Label());
			this->txtPhone = (gcnew System::Windows::Forms::TextBox());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());

			this->lblProgram = (gcnew System::Windows::Forms::Label());
			this->cmbProgram = (gcnew System::Windows::Forms::ComboBox());
			this->lblAdmissionDate = (gcnew System::Windows::Forms::Label());
			this->dtpAdmissionDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblGradYear = (gcnew System::Windows::Forms::Label());
			this->numGradYear = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblAcademicLevel = (gcnew System::Windows::Forms::Label());
			this->cmbAcademicLevel = (gcnew System::Windows::Forms::ComboBox());
			this->lblEnrollmentStatus = (gcnew System::Windows::Forms::Label());
			this->cmbEnrollmentStatus = (gcnew System::Windows::Forms::ComboBox());
			this->lblCgpa = (gcnew System::Windows::Forms::Label());
			this->txtCgpa = (gcnew System::Windows::Forms::TextBox());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDeactivate = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numGradYear))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmStudents::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmStudents::btnRefresh_Click);

			// DataGridView
			this->dgvStudents->AllowUserToAddRows = false;
			this->dgvStudents->AllowUserToDeleteRows = false;
			this->dgvStudents->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvStudents->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvStudents->Location = System::Drawing::Point(15, 52);
			this->dgvStudents->MultiSelect = false;
			this->dgvStudents->Name = L"dgvStudents";
			this->dgvStudents->ReadOnly = true;
			this->dgvStudents->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvStudents->Size = System::Drawing::Size(610, 550);
			this->dgvStudents->TabIndex = 3;
			this->dgvStudents->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmStudents::dgvStudents_CellClick);

			// Person Fields
			this->lblFirstName->AutoSize = true;
			this->lblFirstName->Location = System::Drawing::Point(640, 55);
			this->lblFirstName->Name = L"lblFirstName";
			this->lblFirstName->Text = L"First Name:";

			this->txtFirstName->Location = System::Drawing::Point(775, 52);
			this->txtFirstName->Name = L"txtFirstName";
			this->txtFirstName->Size = System::Drawing::Size(225, 26);
			this->txtFirstName->TabIndex = 4;

			this->lblLastName->AutoSize = true;
			this->lblLastName->Location = System::Drawing::Point(640, 87);
			this->lblLastName->Name = L"lblLastName";
			this->lblLastName->Text = L"Last Name:";

			this->txtLastName->Location = System::Drawing::Point(775, 84);
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->Size = System::Drawing::Size(225, 26);
			this->txtLastName->TabIndex = 5;

			this->lblDob->AutoSize = true;
			this->lblDob->Location = System::Drawing::Point(640, 119);
			this->lblDob->Name = L"lblDob";
			this->lblDob->Text = L"Date of Birth:";

			this->dtpDob->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDob->Location = System::Drawing::Point(775, 116);
			this->dtpDob->Name = L"dtpDob";
			this->dtpDob->Size = System::Drawing::Size(225, 26);
			this->dtpDob->TabIndex = 6;

			this->lblGender->AutoSize = true;
			this->lblGender->Location = System::Drawing::Point(640, 151);
			this->lblGender->Name = L"lblGender";
			this->lblGender->Text = L"Gender:";

			this->cmbGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbGender->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Male", L"Female", L"Other" });
			this->cmbGender->Location = System::Drawing::Point(775, 148);
			this->cmbGender->Name = L"cmbGender";
			this->cmbGender->Size = System::Drawing::Size(225, 28);
			this->cmbGender->TabIndex = 7;

			this->lblNationality->AutoSize = true;
			this->lblNationality->Location = System::Drawing::Point(640, 183);
			this->lblNationality->Name = L"lblNationality";
			this->lblNationality->Text = L"Nationality:";

			this->txtNationality->Location = System::Drawing::Point(775, 180);
			this->txtNationality->Name = L"txtNationality";
			this->txtNationality->Size = System::Drawing::Size(225, 26);
			this->txtNationality->TabIndex = 8;

			this->lblEmail->AutoSize = true;
			this->lblEmail->Location = System::Drawing::Point(640, 215);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->Text = L"Email:";

			this->txtEmail->Location = System::Drawing::Point(775, 212);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(225, 26);
			this->txtEmail->TabIndex = 9;

			this->lblPhone->AutoSize = true;
			this->lblPhone->Location = System::Drawing::Point(640, 247);
			this->lblPhone->Name = L"lblPhone";
			this->lblPhone->Text = L"Phone:";

			this->txtPhone->Location = System::Drawing::Point(775, 244);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(225, 26);
			this->txtPhone->TabIndex = 10;

			this->lblPassword->AutoSize = true;
			this->lblPassword->Location = System::Drawing::Point(640, 279);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Text = L"Password:";

			this->txtPassword->Location = System::Drawing::Point(775, 276);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(225, 26);
			this->txtPassword->TabIndex = 11;
			this->txtPassword->UseSystemPasswordChar = true;

			// Student Fields
			this->lblProgram->AutoSize = true;
			this->lblProgram->Location = System::Drawing::Point(640, 321);
			this->lblProgram->Name = L"lblProgram";
			this->lblProgram->Text = L"Program:";

			this->cmbProgram->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbProgram->Location = System::Drawing::Point(775, 318);
			this->cmbProgram->Name = L"cmbProgram";
			this->cmbProgram->Size = System::Drawing::Size(225, 28);
			this->cmbProgram->TabIndex = 12;

			this->lblAdmissionDate->AutoSize = true;
			this->lblAdmissionDate->Location = System::Drawing::Point(640, 353);
			this->lblAdmissionDate->Name = L"lblAdmissionDate";
			this->lblAdmissionDate->Text = L"Admission Date:";

			this->dtpAdmissionDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpAdmissionDate->Location = System::Drawing::Point(775, 350);
			this->dtpAdmissionDate->Name = L"dtpAdmissionDate";
			this->dtpAdmissionDate->Size = System::Drawing::Size(225, 26);
			this->dtpAdmissionDate->TabIndex = 13;

			this->lblGradYear->AutoSize = true;
			this->lblGradYear->Location = System::Drawing::Point(640, 385);
			this->lblGradYear->Name = L"lblGradYear";
			this->lblGradYear->Text = L"Grad. Year:";

			this->numGradYear->Location = System::Drawing::Point(775, 382);
			this->numGradYear->Maximum = System::Decimal(2100);
			this->numGradYear->Minimum = System::Decimal(2000);
			this->numGradYear->Name = L"numGradYear";
			this->numGradYear->Size = System::Drawing::Size(225, 26);
			this->numGradYear->TabIndex = 14;
			this->numGradYear->Value = System::Decimal(2030);

			this->lblAcademicLevel->AutoSize = true;
			this->lblAcademicLevel->Location = System::Drawing::Point(640, 417);
			this->lblAcademicLevel->Name = L"lblAcademicLevel";
			this->lblAcademicLevel->Text = L"Academic Level:";

			this->cmbAcademicLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAcademicLevel->Items->AddRange(gcnew cli::array<System::Object^>(5) {
				L"100", L"200", L"300", L"400", L"500"
			});
			this->cmbAcademicLevel->Location = System::Drawing::Point(775, 414);
			this->cmbAcademicLevel->Name = L"cmbAcademicLevel";
			this->cmbAcademicLevel->Size = System::Drawing::Size(225, 28);
			this->cmbAcademicLevel->TabIndex = 15;

			this->lblEnrollmentStatus->AutoSize = true;
			this->lblEnrollmentStatus->Location = System::Drawing::Point(640, 449);
			this->lblEnrollmentStatus->Name = L"lblEnrollmentStatus";
			this->lblEnrollmentStatus->Text = L"Status:";

			this->cmbEnrollmentStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEnrollmentStatus->Items->AddRange(gcnew cli::array<System::Object^>(4) {
				L"Active", L"On Leave", L"Graduated", L"Withdrawn"
			});
			this->cmbEnrollmentStatus->Location = System::Drawing::Point(775, 446);
			this->cmbEnrollmentStatus->Name = L"cmbEnrollmentStatus";
			this->cmbEnrollmentStatus->Size = System::Drawing::Size(225, 28);
			this->cmbEnrollmentStatus->TabIndex = 16;

			this->lblCgpa->AutoSize = true;
			this->lblCgpa->Location = System::Drawing::Point(640, 481);
			this->lblCgpa->Name = L"lblCgpa";
			this->lblCgpa->Text = L"CGPA:";

			this->txtCgpa->Location = System::Drawing::Point(775, 478);
			this->txtCgpa->Name = L"txtCgpa";
			this->txtCgpa->ReadOnly = true;
			this->txtCgpa->Size = System::Drawing::Size(225, 26);
			this->txtCgpa->TabIndex = 17;

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(640, 522);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(172, 34);
			this->btnAdd->TabIndex = 18;
			this->btnAdd->Text = L"Add Student";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmStudents::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(828, 522);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(172, 34);
			this->btnUpdate->TabIndex = 19;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmStudents::btnUpdate_Click);

			this->btnDeactivate->Location = System::Drawing::Point(640, 566);
			this->btnDeactivate->Name = L"btnDeactivate";
			this->btnDeactivate->Size = System::Drawing::Size(172, 34);
			this->btnDeactivate->TabIndex = 20;
			this->btnDeactivate->Text = L"Deactivate";
			this->btnDeactivate->UseVisualStyleBackColor = true;
			this->btnDeactivate->Click += gcnew System::EventHandler(this, &frmStudents::btnDeactivate_Click);

			this->btnClear->Location = System::Drawing::Point(828, 566);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(172, 34);
			this->btnClear->TabIndex = 21;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmStudents::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1020, 620);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDeactivate);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->txtCgpa);
			this->Controls->Add(this->lblCgpa);
			this->Controls->Add(this->cmbEnrollmentStatus);
			this->Controls->Add(this->lblEnrollmentStatus);
			this->Controls->Add(this->cmbAcademicLevel);
			this->Controls->Add(this->lblAcademicLevel);
			this->Controls->Add(this->numGradYear);
			this->Controls->Add(this->lblGradYear);
			this->Controls->Add(this->dtpAdmissionDate);
			this->Controls->Add(this->lblAdmissionDate);
			this->Controls->Add(this->cmbProgram);
			this->Controls->Add(this->lblProgram);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtPhone);
			this->Controls->Add(this->lblPhone);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->lblEmail);
			this->Controls->Add(this->txtNationality);
			this->Controls->Add(this->lblNationality);
			this->Controls->Add(this->cmbGender);
			this->Controls->Add(this->lblGender);
			this->Controls->Add(this->dtpDob);
			this->Controls->Add(this->lblDob);
			this->Controls->Add(this->txtLastName);
			this->Controls->Add(this->lblLastName);
			this->Controls->Add(this->txtFirstName);
			this->Controls->Add(this->lblFirstName);
			this->Controls->Add(this->dgvStudents);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmStudents";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Students";
			this->Load += gcnew System::EventHandler(this, &frmStudents::frmStudents_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numGradYear))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadPrograms() {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT program_id, CONCAT(program_code, ' - ', program_name) AS display_name "
				"FROM program ORDER BY program_name");
			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			cmbProgram->DataSource = dt;
			cmbProgram->DisplayMember = "display_name";
			cmbProgram->ValueMember = "program_id";
		}

		void LoadStudents(String^ searchTerm) {
			String^ query =
				"SELECT s.student_id, p.person_id, s.program_id, "
				"p.first_name, p.last_name, p.email, p.phone, "
				"p.date_of_birth, p.gender, p.nationality, p.account_status, "
				"pr.program_code, pr.program_name, s.admission_date, "
				"s.expected_graduation_year, s.academic_level, s.enrollment_status, s.cgpa "
				"FROM student s "
				"INNER JOIN person p ON s.person_id = p.person_id "
				"INNER JOIN program pr ON s.program_id = pr.program_id "
				"WHERE (@search = '' OR p.first_name LIKE @like OR p.last_name LIKE @like "
				"OR p.email LIKE @like OR pr.program_name LIKE @like "
				"OR pr.program_code LIKE @like OR s.academic_level LIKE @like) "
				"ORDER BY s.student_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvStudents->DataSource = dt;

			if (dgvStudents->Columns->Contains("person_id")) {
				dgvStudents->Columns["person_id"]->Visible = false;
			}
			if (dgvStudents->Columns->Contains("program_id")) {
				dgvStudents->Columns["program_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedPersonId = 0;
			selectedStudentId = 0;
			txtFirstName->Clear();
			txtLastName->Clear();
			dtpDob->Value = DateTime(2004, 1, 1);
			if (cmbGender->Items->Count > 0) cmbGender->SelectedIndex = 0;
			txtNationality->Clear();
			txtEmail->Clear();
			txtPhone->Clear();
			txtPassword->Clear();
			if (cmbProgram->Items->Count > 0) cmbProgram->SelectedIndex = 0;
			dtpAdmissionDate->Value = DateTime::Now.Date;
			int gradYear = DateTime::Now.Year + 4;
			if (gradYear < 2000) gradYear = 2000;
			if (gradYear > 2100) gradYear = 2100;
			numGradYear->Value = System::Decimal(gradYear);
			if (cmbAcademicLevel->Items->Count > 0) cmbAcademicLevel->SelectedIndex = 0; // 100
			if (cmbEnrollmentStatus->Items->Count > 0) cmbEnrollmentStatus->SelectedIndex = 0; // Active
			txtCgpa->Text = "0.00";
		}

		bool ValidateInputs(bool requirePassword) {
			if (String::IsNullOrWhiteSpace(txtFirstName->Text) ||
				String::IsNullOrWhiteSpace(txtLastName->Text) ||
				String::IsNullOrWhiteSpace(txtEmail->Text)) {
				MessageBox::Show("First Name, Last Name, and Email are required.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (!Utils::IsValidEmail(txtEmail->Text)) {
				MessageBox::Show("Please enter a valid email address.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (requirePassword && String::IsNullOrWhiteSpace(txtPassword->Text)) {
				MessageBox::Show("Please enter an initial password for the new student.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (!Utils::HasSelectedValue(cmbProgram)) {
				MessageBox::Show("Please select a program.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (cmbGender->SelectedIndex < 0 ||
				cmbAcademicLevel->SelectedIndex < 0 ||
				cmbEnrollmentStatus->SelectedIndex < 0) {
				MessageBox::Show("Please select valid options for Gender, Academic Level, and Status.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (numGradYear->Value <= System::Decimal(0)) {
				MessageBox::Show("Please enter a valid expected graduation year.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		System::Void frmStudents_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadPrograms();
				ClearFields();
				LoadStudents("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load student records. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadStudents(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search student records. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadPrograms();
				LoadStudents("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh student records. Please try again.");
			}
		}

		System::Void dgvStudents_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvStudents->Rows[e->RowIndex];
			selectedStudentId = Convert::ToInt32(row->Cells["student_id"]->Value);
			selectedPersonId = Convert::ToInt32(row->Cells["person_id"]->Value);

			txtFirstName->Text = row->Cells["first_name"]->Value->ToString();
			txtLastName->Text = row->Cells["last_name"]->Value->ToString();
			if (row->Cells["date_of_birth"]->Value != DBNull::Value) {
				dtpDob->Value = Convert::ToDateTime(row->Cells["date_of_birth"]->Value);
			}
			cmbGender->Text = row->Cells["gender"]->Value->ToString();
			txtNationality->Text = row->Cells["nationality"]->Value->ToString();
			txtEmail->Text = row->Cells["email"]->Value->ToString();
			txtPhone->Text = row->Cells["phone"]->Value->ToString();
			txtPassword->Clear(); // Leave blank unless resetting password

			cmbProgram->SelectedValue = Convert::ToInt32(row->Cells["program_id"]->Value);
			if (row->Cells["admission_date"]->Value != DBNull::Value) {
				dtpAdmissionDate->Value = Convert::ToDateTime(row->Cells["admission_date"]->Value);
			}
			if (row->Cells["expected_graduation_year"]->Value != DBNull::Value) {
				int gy = Convert::ToInt32(row->Cells["expected_graduation_year"]->Value);
				if (gy >= 2000 && gy <= 2100) {
					numGradYear->Value = System::Decimal(gy);
				}
			}
			cmbAcademicLevel->Text = row->Cells["academic_level"]->Value->ToString();
			cmbEnrollmentStatus->Text = row->Cells["enrollment_status"]->Value->ToString();
			if (row->Cells["cgpa"]->Value != DBNull::Value) {
				txtCgpa->Text = Convert::ToDouble(row->Cells["cgpa"]->Value).ToString("F2");
			}
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs(true)) return;

			try {
				String^ personSql =
					"INSERT INTO person (first_name, last_name, date_of_birth, gender, nationality, "
					"email, phone, password_hash, user_role, account_status) "
					"VALUES (@fn, @ln, @dob, @gender, @nat, @email, @phone, @pass, 'Student', 'Active'); "
					"SELECT LAST_INSERT_ID() AS new_id;";

				MySqlCommand^ personCmd = gcnew MySqlCommand(personSql);
				personCmd->Parameters->AddWithValue("@fn", txtFirstName->Text->Trim());
				personCmd->Parameters->AddWithValue("@ln", txtLastName->Text->Trim());
				personCmd->Parameters->AddWithValue("@dob", dtpDob->Value.Date);
				personCmd->Parameters->AddWithValue("@gender", cmbGender->Text);
				personCmd->Parameters->AddWithValue("@nat", txtNationality->Text->Trim());
				personCmd->Parameters->AddWithValue("@email", txtEmail->Text->Trim());
				personCmd->Parameters->AddWithValue("@phone", txtPhone->Text->Trim());
				personCmd->Parameters->AddWithValue("@pass", Utils::HashPassword(txtPassword->Text));

				DataTable^ idDt = DatabaseManager::ExecuteQuery(personCmd);
				int newPersonId = Convert::ToInt32(idDt->Rows[0]["new_id"]);

				String^ stuSql =
					"INSERT INTO student (person_id, program_id, admission_date, expected_graduation_year, "
					"academic_level, enrollment_status, cgpa) "
					"VALUES (@pid, @progId, @admDate, @gradYear, @level, @status, 0.00)";

				MySqlCommand^ stuCmd = gcnew MySqlCommand(stuSql);
				stuCmd->Parameters->AddWithValue("@pid", newPersonId);
				stuCmd->Parameters->AddWithValue("@progId", Convert::ToInt32(cmbProgram->SelectedValue));
				stuCmd->Parameters->AddWithValue("@admDate", dtpAdmissionDate->Value.Date);
				stuCmd->Parameters->AddWithValue("@gradYear", Convert::ToInt32(numGradYear->Value));
				stuCmd->Parameters->AddWithValue("@level", cmbAcademicLevel->Text);
				stuCmd->Parameters->AddWithValue("@status", cmbEnrollmentStatus->Text);

				DatabaseManager::ExecuteNonQuery(stuCmd);

				MessageBox::Show("Student added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadStudents("");
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to add the student right now. Please try again.",
					"A user with that email already exists.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while adding the student. Please try again.");
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedStudentId == 0 || selectedPersonId == 0) {
				MessageBox::Show("Select a student from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!ValidateInputs(false)) return;

			try {
				bool updatePassword = !String::IsNullOrWhiteSpace(txtPassword->Text);
				String^ personSql = updatePassword
					? "UPDATE person SET first_name=@fn, last_name=@ln, date_of_birth=@dob, gender=@gender, "
					"nationality=@nat, email=@email, phone=@phone, password_hash=@pass WHERE person_id=@pid"
					: "UPDATE person SET first_name=@fn, last_name=@ln, date_of_birth=@dob, gender=@gender, "
					"nationality=@nat, email=@email, phone=@phone WHERE person_id=@pid";

				MySqlCommand^ personCmd = gcnew MySqlCommand(personSql);
				personCmd->Parameters->AddWithValue("@fn", txtFirstName->Text->Trim());
				personCmd->Parameters->AddWithValue("@ln", txtLastName->Text->Trim());
				personCmd->Parameters->AddWithValue("@dob", dtpDob->Value.Date);
				personCmd->Parameters->AddWithValue("@gender", cmbGender->Text);
				personCmd->Parameters->AddWithValue("@nat", txtNationality->Text->Trim());
				personCmd->Parameters->AddWithValue("@email", txtEmail->Text->Trim());
				personCmd->Parameters->AddWithValue("@phone", txtPhone->Text->Trim());
				if (updatePassword) {
					personCmd->Parameters->AddWithValue("@pass", Utils::HashPassword(txtPassword->Text));
				}
				personCmd->Parameters->AddWithValue("@pid", selectedPersonId);
				DatabaseManager::ExecuteNonQuery(personCmd);

				String^ stuSql =
					"UPDATE student SET program_id=@progId, admission_date=@admDate, "
					"expected_graduation_year=@gradYear, academic_level=@level, enrollment_status=@status "
					"WHERE student_id=@sid";

				MySqlCommand^ stuCmd = gcnew MySqlCommand(stuSql);
				stuCmd->Parameters->AddWithValue("@progId", Convert::ToInt32(cmbProgram->SelectedValue));
				stuCmd->Parameters->AddWithValue("@admDate", dtpAdmissionDate->Value.Date);
				stuCmd->Parameters->AddWithValue("@gradYear", Convert::ToInt32(numGradYear->Value));
				stuCmd->Parameters->AddWithValue("@level", cmbAcademicLevel->Text);
				stuCmd->Parameters->AddWithValue("@status", cmbEnrollmentStatus->Text);
				stuCmd->Parameters->AddWithValue("@sid", selectedStudentId);
				DatabaseManager::ExecuteNonQuery(stuCmd);

				MessageBox::Show("Student record updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadStudents(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the student record right now. Please try again.",
					"That email is already used by another account.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while updating the student record. Please try again.");
			}
		}

		System::Void btnDeactivate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedPersonId == 0) {
				MessageBox::Show("Select a student from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Deactivate this student's login account?", "Confirm Deactivate",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"UPDATE person SET account_status = 'Inactive' WHERE person_id = @pid");
				cmd->Parameters->AddWithValue("@pid", selectedPersonId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Student account deactivated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadStudents(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to deactivate the account right now. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
