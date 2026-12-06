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

	public ref class frmFaculty : public System::Windows::Forms::Form
	{
	private:
		int selectedPersonId;
		int selectedFacultyId;

	public:
		frmFaculty(void)
		{
			InitializeComponent();
			selectedPersonId = 0;
			selectedFacultyId = 0;
		}

	protected:
		~frmFaculty()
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
		System::Windows::Forms::DataGridView^ dgvFaculty;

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

		// Faculty inputs
		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cmbDepartment;
		System::Windows::Forms::Label^ lblAcademicRank;
		System::Windows::Forms::ComboBox^ cmbAcademicRank;
		System::Windows::Forms::Label^ lblSpecialization;
		System::Windows::Forms::TextBox^ txtSpecialization;
		System::Windows::Forms::Label^ lblEmploymentDate;
		System::Windows::Forms::DateTimePicker^ dtpEmploymentDate;
		System::Windows::Forms::Label^ lblOfficeLocation;
		System::Windows::Forms::TextBox^ txtOfficeLocation;
		System::Windows::Forms::Label^ lblEmploymentStatus;
		System::Windows::Forms::ComboBox^ cmbEmploymentStatus;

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
			this->dgvFaculty = (gcnew System::Windows::Forms::DataGridView());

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

			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cmbDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblAcademicRank = (gcnew System::Windows::Forms::Label());
			this->cmbAcademicRank = (gcnew System::Windows::Forms::ComboBox());
			this->lblSpecialization = (gcnew System::Windows::Forms::Label());
			this->txtSpecialization = (gcnew System::Windows::Forms::TextBox());
			this->lblEmploymentDate = (gcnew System::Windows::Forms::Label());
			this->dtpEmploymentDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblOfficeLocation = (gcnew System::Windows::Forms::Label());
			this->txtOfficeLocation = (gcnew System::Windows::Forms::TextBox());
			this->lblEmploymentStatus = (gcnew System::Windows::Forms::Label());
			this->cmbEmploymentStatus = (gcnew System::Windows::Forms::ComboBox());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDeactivate = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFaculty))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmFaculty::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmFaculty::btnRefresh_Click);

			// DataGridView
			this->dgvFaculty->AllowUserToAddRows = false;
			this->dgvFaculty->AllowUserToDeleteRows = false;
			this->dgvFaculty->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvFaculty->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvFaculty->Location = System::Drawing::Point(15, 52);
			this->dgvFaculty->MultiSelect = false;
			this->dgvFaculty->Name = L"dgvFaculty";
			this->dgvFaculty->ReadOnly = true;
			this->dgvFaculty->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvFaculty->Size = System::Drawing::Size(610, 550);
			this->dgvFaculty->TabIndex = 3;
			this->dgvFaculty->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmFaculty::dgvFaculty_CellClick);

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

			// Faculty Fields
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(640, 321);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Text = L"Department:";

			this->cmbDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDepartment->Location = System::Drawing::Point(775, 318);
			this->cmbDepartment->Name = L"cmbDepartment";
			this->cmbDepartment->Size = System::Drawing::Size(225, 28);
			this->cmbDepartment->TabIndex = 12;

			this->lblAcademicRank->AutoSize = true;
			this->lblAcademicRank->Location = System::Drawing::Point(640, 353);
			this->lblAcademicRank->Name = L"lblAcademicRank";
			this->lblAcademicRank->Text = L"Academic Rank:";

			this->cmbAcademicRank->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAcademicRank->Items->AddRange(gcnew cli::array<System::Object^>(5) {
				L"Professor", L"Associate Professor", L"Senior Lecturer", L"Lecturer", L"Assistant Lecturer"
			});
			this->cmbAcademicRank->Location = System::Drawing::Point(775, 350);
			this->cmbAcademicRank->Name = L"cmbAcademicRank";
			this->cmbAcademicRank->Size = System::Drawing::Size(225, 28);
			this->cmbAcademicRank->TabIndex = 13;

			this->lblSpecialization->AutoSize = true;
			this->lblSpecialization->Location = System::Drawing::Point(640, 385);
			this->lblSpecialization->Name = L"lblSpecialization";
			this->lblSpecialization->Text = L"Specialization:";

			this->txtSpecialization->Location = System::Drawing::Point(775, 382);
			this->txtSpecialization->Name = L"txtSpecialization";
			this->txtSpecialization->Size = System::Drawing::Size(225, 26);
			this->txtSpecialization->TabIndex = 14;

			this->lblEmploymentDate->AutoSize = true;
			this->lblEmploymentDate->Location = System::Drawing::Point(640, 417);
			this->lblEmploymentDate->Name = L"lblEmploymentDate";
			this->lblEmploymentDate->Text = L"Hire Date:";

			this->dtpEmploymentDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpEmploymentDate->Location = System::Drawing::Point(775, 414);
			this->dtpEmploymentDate->Name = L"dtpEmploymentDate";
			this->dtpEmploymentDate->Size = System::Drawing::Size(225, 26);
			this->dtpEmploymentDate->TabIndex = 15;

			this->lblOfficeLocation->AutoSize = true;
			this->lblOfficeLocation->Location = System::Drawing::Point(640, 449);
			this->lblOfficeLocation->Name = L"lblOfficeLocation";
			this->lblOfficeLocation->Text = L"Office Location:";

			this->txtOfficeLocation->Location = System::Drawing::Point(775, 446);
			this->txtOfficeLocation->Name = L"txtOfficeLocation";
			this->txtOfficeLocation->Size = System::Drawing::Size(225, 26);
			this->txtOfficeLocation->TabIndex = 16;

			this->lblEmploymentStatus->AutoSize = true;
			this->lblEmploymentStatus->Location = System::Drawing::Point(640, 481);
			this->lblEmploymentStatus->Name = L"lblEmploymentStatus";
			this->lblEmploymentStatus->Text = L"Status:";

			this->cmbEmploymentStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEmploymentStatus->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Active", L"On Leave", L"Retired" });
			this->cmbEmploymentStatus->Location = System::Drawing::Point(775, 478);
			this->cmbEmploymentStatus->Name = L"cmbEmploymentStatus";
			this->cmbEmploymentStatus->Size = System::Drawing::Size(225, 28);
			this->cmbEmploymentStatus->TabIndex = 17;

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(640, 522);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(172, 34);
			this->btnAdd->TabIndex = 18;
			this->btnAdd->Text = L"Add Faculty";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmFaculty::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(828, 522);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(172, 34);
			this->btnUpdate->TabIndex = 19;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmFaculty::btnUpdate_Click);

			this->btnDeactivate->Location = System::Drawing::Point(640, 566);
			this->btnDeactivate->Name = L"btnDeactivate";
			this->btnDeactivate->Size = System::Drawing::Size(172, 34);
			this->btnDeactivate->TabIndex = 20;
			this->btnDeactivate->Text = L"Deactivate";
			this->btnDeactivate->UseVisualStyleBackColor = true;
			this->btnDeactivate->Click += gcnew System::EventHandler(this, &frmFaculty::btnDeactivate_Click);

			this->btnClear->Location = System::Drawing::Point(828, 566);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(172, 34);
			this->btnClear->TabIndex = 21;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmFaculty::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1020, 620);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDeactivate);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->cmbEmploymentStatus);
			this->Controls->Add(this->lblEmploymentStatus);
			this->Controls->Add(this->txtOfficeLocation);
			this->Controls->Add(this->lblOfficeLocation);
			this->Controls->Add(this->dtpEmploymentDate);
			this->Controls->Add(this->lblEmploymentDate);
			this->Controls->Add(this->txtSpecialization);
			this->Controls->Add(this->lblSpecialization);
			this->Controls->Add(this->cmbAcademicRank);
			this->Controls->Add(this->lblAcademicRank);
			this->Controls->Add(this->cmbDepartment);
			this->Controls->Add(this->lblDepartment);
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
			this->Controls->Add(this->dgvFaculty);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmFaculty";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Faculty";
			this->Load += gcnew System::EventHandler(this, &frmFaculty::frmFaculty_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFaculty))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadDepartments() {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT department_id, department_name FROM department ORDER BY department_name");
			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			cmbDepartment->DataSource = dt;
			cmbDepartment->DisplayMember = "department_name";
			cmbDepartment->ValueMember = "department_id";
		}

		void LoadFaculty(String^ searchTerm) {
			String^ query =
				"SELECT f.faculty_id, p.person_id, f.department_id, "
				"p.first_name, p.last_name, p.email, p.phone, "
				"p.date_of_birth, p.gender, p.nationality, p.account_status, "
				"d.department_name, f.academic_rank, f.specialization, "
				"f.employment_date, f.office_location, f.employment_status "
				"FROM faculty f "
				"INNER JOIN person p ON f.person_id = p.person_id "
				"INNER JOIN department d ON f.department_id = d.department_id "
				"WHERE (@search = '' OR p.first_name LIKE @like OR p.last_name LIKE @like "
				"OR p.email LIKE @like OR d.department_name LIKE @like OR f.specialization LIKE @like) "
				"ORDER BY f.faculty_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvFaculty->DataSource = dt;

			if (dgvFaculty->Columns->Contains("person_id")) {
				dgvFaculty->Columns["person_id"]->Visible = false;
			}
			if (dgvFaculty->Columns->Contains("department_id")) {
				dgvFaculty->Columns["department_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedPersonId = 0;
			selectedFacultyId = 0;
			txtFirstName->Clear();
			txtLastName->Clear();
			dtpDob->Value = DateTime(1985, 1, 1);
			if (cmbGender->Items->Count > 0) cmbGender->SelectedIndex = 0;
			txtNationality->Clear();
			txtEmail->Clear();
			txtPhone->Clear();
			txtPassword->Clear();
			if (cmbDepartment->Items->Count > 0) cmbDepartment->SelectedIndex = 0;
			if (cmbAcademicRank->Items->Count > 0) cmbAcademicRank->SelectedIndex = 3; // Lecturer
			txtSpecialization->Clear();
			dtpEmploymentDate->Value = DateTime::Now;
			txtOfficeLocation->Clear();
			if (cmbEmploymentStatus->Items->Count > 0) cmbEmploymentStatus->SelectedIndex = 0; // Active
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
				MessageBox::Show("Please enter an initial password for the new lecturer.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (!Utils::HasSelectedValue(cmbDepartment)) {
				MessageBox::Show("Please select a department.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (cmbGender->SelectedIndex < 0 ||
				cmbAcademicRank->SelectedIndex < 0 ||
				cmbEmploymentStatus->SelectedIndex < 0) {
				MessageBox::Show("Please select valid options for Gender, Academic Rank, and Status.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		System::Void frmFaculty_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadDepartments();
				ClearFields();
				LoadFaculty("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load faculty records. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadFaculty(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search faculty records. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadFaculty("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh faculty records. Please try again.");
			}
		}

		System::Void dgvFaculty_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvFaculty->Rows[e->RowIndex];
			selectedFacultyId = Convert::ToInt32(row->Cells["faculty_id"]->Value);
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

			cmbDepartment->SelectedValue = Convert::ToInt32(row->Cells["department_id"]->Value);
			cmbAcademicRank->Text = row->Cells["academic_rank"]->Value->ToString();
			txtSpecialization->Text = row->Cells["specialization"]->Value->ToString();
			if (row->Cells["employment_date"]->Value != DBNull::Value) {
				dtpEmploymentDate->Value = Convert::ToDateTime(row->Cells["employment_date"]->Value);
			}
			txtOfficeLocation->Text = row->Cells["office_location"]->Value->ToString();
			cmbEmploymentStatus->Text = row->Cells["employment_status"]->Value->ToString();
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs(true)) return;

			try {
				// Insert person and fetch LAST_INSERT_ID() on the same connection
				String^ personSql =
					"INSERT INTO person (first_name, last_name, date_of_birth, gender, nationality, "
					"email, phone, password_hash, user_role, account_status) "
					"VALUES (@fn, @ln, @dob, @gender, @nat, @email, @phone, @pass, 'Faculty', 'Active'); "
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

				String^ facSql =
					"INSERT INTO faculty (person_id, department_id, academic_rank, specialization, "
					"employment_date, office_location, employment_status) "
					"VALUES (@pid, @deptId, @rank, @spec, @empDate, @office, @empStatus)";

				MySqlCommand^ facCmd = gcnew MySqlCommand(facSql);
				facCmd->Parameters->AddWithValue("@pid", newPersonId);
				facCmd->Parameters->AddWithValue("@deptId", Convert::ToInt32(cmbDepartment->SelectedValue));
				facCmd->Parameters->AddWithValue("@rank", cmbAcademicRank->Text);
				facCmd->Parameters->AddWithValue("@spec", txtSpecialization->Text->Trim());
				facCmd->Parameters->AddWithValue("@empDate", dtpEmploymentDate->Value.Date);
				facCmd->Parameters->AddWithValue("@office", txtOfficeLocation->Text->Trim());
				facCmd->Parameters->AddWithValue("@empStatus", cmbEmploymentStatus->Text);

				DatabaseManager::ExecuteNonQuery(facCmd);

				MessageBox::Show("Faculty member added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadFaculty("");
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to add the faculty member right now. Please try again.",
					"A user with that email already exists.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while adding the faculty member. Please try again.");
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedFacultyId == 0 || selectedPersonId == 0) {
				MessageBox::Show("Select a faculty member from the table first.", "No Selection",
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

				String^ facSql =
					"UPDATE faculty SET department_id=@deptId, academic_rank=@rank, specialization=@spec, "
					"employment_date=@empDate, office_location=@office, employment_status=@empStatus "
					"WHERE faculty_id=@fid";

				MySqlCommand^ facCmd = gcnew MySqlCommand(facSql);
				facCmd->Parameters->AddWithValue("@deptId", Convert::ToInt32(cmbDepartment->SelectedValue));
				facCmd->Parameters->AddWithValue("@rank", cmbAcademicRank->Text);
				facCmd->Parameters->AddWithValue("@spec", txtSpecialization->Text->Trim());
				facCmd->Parameters->AddWithValue("@empDate", dtpEmploymentDate->Value.Date);
				facCmd->Parameters->AddWithValue("@office", txtOfficeLocation->Text->Trim());
				facCmd->Parameters->AddWithValue("@empStatus", cmbEmploymentStatus->Text);
				facCmd->Parameters->AddWithValue("@fid", selectedFacultyId);
				DatabaseManager::ExecuteNonQuery(facCmd);

				MessageBox::Show("Faculty record updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadFaculty(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the faculty record right now. Please try again.",
					"That email is already used by another account.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while updating the faculty record. Please try again.");
			}
		}

		System::Void btnDeactivate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedPersonId == 0) {
				MessageBox::Show("Select a faculty member from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Deactivate this lecturer's login account?", "Confirm Deactivate",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"UPDATE person SET account_status = 'Inactive' WHERE person_id = @pid");
				cmd->Parameters->AddWithValue("@pid", selectedPersonId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Faculty account deactivated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadFaculty(txtSearch->Text->Trim());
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