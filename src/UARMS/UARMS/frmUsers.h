#pragma once

#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "utils/Utils.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmUsers : public System::Windows::Forms::Form
	{
	private:
		Person^ currentUser;
		int selectedPersonId;
		int selectedAdminId;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmUsers(void)
		{
			InitializeComponent();
			currentUser = nullptr;
			selectedPersonId = 0;
			selectedAdminId = 0;
		}

		frmUsers(Person^ user)
		{
			InitializeComponent();
			currentUser = user;
			selectedPersonId = 0;
			selectedAdminId = 0;
		}

	protected:
		~frmUsers()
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
		System::Windows::Forms::DataGridView^ dgvUsers;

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
		System::Windows::Forms::Label^ lblUserRole;
		System::Windows::Forms::ComboBox^ cmbUserRole;
		System::Windows::Forms::Label^ lblAccountStatus;
		System::Windows::Forms::ComboBox^ cmbAccountStatus;

		// Admin/Staff inputs
		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cmbDepartment;
		System::Windows::Forms::Label^ lblRoleOrPosition;
		System::Windows::Forms::TextBox^ txtRoleOrPosition;
		System::Windows::Forms::Label^ lblAccessLevel;
		System::Windows::Forms::ComboBox^ cmbAccessLevel;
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
			this->dgvUsers = (gcnew System::Windows::Forms::DataGridView());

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
			this->lblUserRole = (gcnew System::Windows::Forms::Label());
			this->cmbUserRole = (gcnew System::Windows::Forms::ComboBox());
			this->lblAccountStatus = (gcnew System::Windows::Forms::Label());
			this->cmbAccountStatus = (gcnew System::Windows::Forms::ComboBox());

			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cmbDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblRoleOrPosition = (gcnew System::Windows::Forms::Label());
			this->txtRoleOrPosition = (gcnew System::Windows::Forms::TextBox());
			this->lblAccessLevel = (gcnew System::Windows::Forms::Label());
			this->cmbAccessLevel = (gcnew System::Windows::Forms::ComboBox());
			this->lblEmploymentStatus = (gcnew System::Windows::Forms::Label());
			this->cmbEmploymentStatus = (gcnew System::Windows::Forms::ComboBox());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDeactivate = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsers))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmUsers::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmUsers::btnRefresh_Click);

			// DataGridView
			this->dgvUsers->AllowUserToAddRows = false;
			this->dgvUsers->AllowUserToDeleteRows = false;
			this->dgvUsers->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvUsers->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvUsers->Location = System::Drawing::Point(15, 52);
			this->dgvUsers->MultiSelect = false;
			this->dgvUsers->Name = L"dgvUsers";
			this->dgvUsers->ReadOnly = true;
			this->dgvUsers->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvUsers->Size = System::Drawing::Size(600, 580);
			this->dgvUsers->TabIndex = 3;
			this->dgvUsers->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmUsers::dgvUsers_CellClick);

			// Person Fields
			this->lblFirstName->AutoSize = true;
			this->lblFirstName->Location = System::Drawing::Point(630, 55);
			this->lblFirstName->Name = L"lblFirstName";
			this->lblFirstName->Text = L"First Name:";

			this->txtFirstName->Location = System::Drawing::Point(765, 52);
			this->txtFirstName->Name = L"txtFirstName";
			this->txtFirstName->Size = System::Drawing::Size(235, 26);
			this->txtFirstName->TabIndex = 4;

			this->lblLastName->AutoSize = true;
			this->lblLastName->Location = System::Drawing::Point(630, 85);
			this->lblLastName->Name = L"lblLastName";
			this->lblLastName->Text = L"Last Name:";

			this->txtLastName->Location = System::Drawing::Point(765, 82);
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->Size = System::Drawing::Size(235, 26);
			this->txtLastName->TabIndex = 5;

			this->lblDob->AutoSize = true;
			this->lblDob->Location = System::Drawing::Point(630, 115);
			this->lblDob->Name = L"lblDob";
			this->lblDob->Text = L"Date of Birth:";

			this->dtpDob->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDob->Location = System::Drawing::Point(765, 112);
			this->dtpDob->Name = L"dtpDob";
			this->dtpDob->Size = System::Drawing::Size(235, 26);
			this->dtpDob->TabIndex = 6;

			this->lblGender->AutoSize = true;
			this->lblGender->Location = System::Drawing::Point(630, 145);
			this->lblGender->Name = L"lblGender";
			this->lblGender->Text = L"Gender:";

			this->cmbGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbGender->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Male", L"Female", L"Other" });
			this->cmbGender->Location = System::Drawing::Point(765, 142);
			this->cmbGender->Name = L"cmbGender";
			this->cmbGender->Size = System::Drawing::Size(235, 28);
			this->cmbGender->TabIndex = 7;

			this->lblNationality->AutoSize = true;
			this->lblNationality->Location = System::Drawing::Point(630, 175);
			this->lblNationality->Name = L"lblNationality";
			this->lblNationality->Text = L"Nationality:";

			this->txtNationality->Location = System::Drawing::Point(765, 172);
			this->txtNationality->Name = L"txtNationality";
			this->txtNationality->Size = System::Drawing::Size(235, 26);
			this->txtNationality->TabIndex = 8;

			this->lblEmail->AutoSize = true;
			this->lblEmail->Location = System::Drawing::Point(630, 205);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->Text = L"Email:";

			this->txtEmail->Location = System::Drawing::Point(765, 202);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(235, 26);
			this->txtEmail->TabIndex = 9;

			this->lblPhone->AutoSize = true;
			this->lblPhone->Location = System::Drawing::Point(630, 235);
			this->lblPhone->Name = L"lblPhone";
			this->lblPhone->Text = L"Phone:";

			this->txtPhone->Location = System::Drawing::Point(765, 232);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(235, 26);
			this->txtPhone->TabIndex = 10;

			this->lblPassword->AutoSize = true;
			this->lblPassword->Location = System::Drawing::Point(630, 265);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Text = L"Password:";

			this->txtPassword->Location = System::Drawing::Point(765, 262);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(235, 26);
			this->txtPassword->TabIndex = 11;
			this->txtPassword->UseSystemPasswordChar = true;

			this->lblUserRole->AutoSize = true;
			this->lblUserRole->Location = System::Drawing::Point(630, 295);
			this->lblUserRole->Name = L"lblUserRole";
			this->lblUserRole->Text = L"User Role:";

			this->cmbUserRole->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbUserRole->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Admin", L"Registry", L"Finance" });
			this->cmbUserRole->Location = System::Drawing::Point(765, 292);
			this->cmbUserRole->Name = L"cmbUserRole";
			this->cmbUserRole->Size = System::Drawing::Size(235, 28);
			this->cmbUserRole->TabIndex = 12;
			this->cmbUserRole->SelectedIndexChanged += gcnew System::EventHandler(this, &frmUsers::cmbUserRole_SelectedIndexChanged);

			this->lblAccountStatus->AutoSize = true;
			this->lblAccountStatus->Location = System::Drawing::Point(630, 325);
			this->lblAccountStatus->Name = L"lblAccountStatus";
			this->lblAccountStatus->Text = L"Account Status:";

			this->cmbAccountStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAccountStatus->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Active", L"Inactive", L"Suspended" });
			this->cmbAccountStatus->Location = System::Drawing::Point(765, 322);
			this->cmbAccountStatus->Name = L"cmbAccountStatus";
			this->cmbAccountStatus->Size = System::Drawing::Size(235, 28);
			this->cmbAccountStatus->TabIndex = 13;

			// Admin / Staff Fields
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(630, 369);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Text = L"Department:";

			this->cmbDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDepartment->Location = System::Drawing::Point(765, 366);
			this->cmbDepartment->Name = L"cmbDepartment";
			this->cmbDepartment->Size = System::Drawing::Size(235, 28);
			this->cmbDepartment->TabIndex = 14;

			this->lblRoleOrPosition->AutoSize = true;
			this->lblRoleOrPosition->Location = System::Drawing::Point(630, 399);
			this->lblRoleOrPosition->Name = L"lblRoleOrPosition";
			this->lblRoleOrPosition->Text = L"Position Title:";

			this->txtRoleOrPosition->Location = System::Drawing::Point(765, 396);
			this->txtRoleOrPosition->Name = L"txtRoleOrPosition";
			this->txtRoleOrPosition->Size = System::Drawing::Size(235, 26);
			this->txtRoleOrPosition->TabIndex = 15;

			this->lblAccessLevel->AutoSize = true;
			this->lblAccessLevel->Location = System::Drawing::Point(630, 429);
			this->lblAccessLevel->Name = L"lblAccessLevel";
			this->lblAccessLevel->Text = L"Access Level:";

			this->cmbAccessLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAccessLevel->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Full", L"Registry", L"Finance" });
			this->cmbAccessLevel->Location = System::Drawing::Point(765, 426);
			this->cmbAccessLevel->Name = L"cmbAccessLevel";
			this->cmbAccessLevel->Size = System::Drawing::Size(235, 28);
			this->cmbAccessLevel->TabIndex = 16;

			this->lblEmploymentStatus->AutoSize = true;
			this->lblEmploymentStatus->Location = System::Drawing::Point(630, 459);
			this->lblEmploymentStatus->Name = L"lblEmploymentStatus";
			this->lblEmploymentStatus->Text = L"Emp. Status:";

			this->cmbEmploymentStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEmploymentStatus->Items->AddRange(gcnew cli::array<System::Object^>(3) { L"Active", L"On Leave", L"Inactive" });
			this->cmbEmploymentStatus->Location = System::Drawing::Point(765, 456);
			this->cmbEmploymentStatus->Name = L"cmbEmploymentStatus";
			this->cmbEmploymentStatus->Size = System::Drawing::Size(235, 28);
			this->cmbEmploymentStatus->TabIndex = 17;

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(630, 508);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(180, 34);
			this->btnAdd->TabIndex = 18;
			this->btnAdd->Text = L"Add Staff";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmUsers::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(820, 508);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(180, 34);
			this->btnUpdate->TabIndex = 19;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmUsers::btnUpdate_Click);

			this->btnDeactivate->Location = System::Drawing::Point(630, 552);
			this->btnDeactivate->Name = L"btnDeactivate";
			this->btnDeactivate->Size = System::Drawing::Size(180, 34);
			this->btnDeactivate->TabIndex = 20;
			this->btnDeactivate->Text = L"Deactivate";
			this->btnDeactivate->UseVisualStyleBackColor = true;
			this->btnDeactivate->Click += gcnew System::EventHandler(this, &frmUsers::btnDeactivate_Click);

			this->btnClear->Location = System::Drawing::Point(820, 552);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(180, 34);
			this->btnClear->TabIndex = 21;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmUsers::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1020, 650);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDeactivate);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->cmbEmploymentStatus);
			this->Controls->Add(this->lblEmploymentStatus);
			this->Controls->Add(this->cmbAccessLevel);
			this->Controls->Add(this->lblAccessLevel);
			this->Controls->Add(this->txtRoleOrPosition);
			this->Controls->Add(this->lblRoleOrPosition);
			this->Controls->Add(this->cmbDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->cmbAccountStatus);
			this->Controls->Add(this->lblAccountStatus);
			this->Controls->Add(this->cmbUserRole);
			this->Controls->Add(this->lblUserRole);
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
			this->Controls->Add(this->dgvUsers);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmUsers";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Staff / Users";
			this->Load += gcnew System::EventHandler(this, &frmUsers::frmUsers_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsers))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadDepartments() {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT department_id, department_name FROM department ORDER BY department_name");
			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);

			// Allow unassigned (NULL) department_id as permitted by the admin table schema
			DataRow^ noneRow = dt->NewRow();
			int noneId = 0;
			noneRow["department_id"] = noneId;
			noneRow["department_name"] = "(None)";
			dt->Rows->InsertAt(noneRow, 0);

			cmbDepartment->DataSource = dt;
			cmbDepartment->DisplayMember = "department_name";
			cmbDepartment->ValueMember = "department_id";
		}

		void LoadUsers(String^ searchTerm) {
			String^ query =
				"SELECT a.admin_id, p.person_id, a.department_id, "
				"p.first_name, p.last_name, p.email, p.phone, "
				"p.date_of_birth, p.gender, p.nationality, "
				"p.user_role, p.account_status, "
				"COALESCE(d.department_name, '') AS department_name, "
				"a.role_or_position, a.access_level, a.employment_status "
				"FROM admin a "
				"INNER JOIN person p ON a.person_id = p.person_id "
				"LEFT JOIN department d ON a.department_id = d.department_id "
				"WHERE p.user_role IN ('Admin', 'Registry', 'Finance') "
				"AND (@search = '' OR p.first_name LIKE @like OR p.last_name LIKE @like "
				"OR p.email LIKE @like OR p.user_role LIKE @like "
				"OR a.role_or_position LIKE @like OR COALESCE(d.department_name, '') LIKE @like) "
				"ORDER BY a.admin_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvUsers->DataSource = dt;

			if (dgvUsers->Columns->Contains("person_id")) {
				dgvUsers->Columns["person_id"]->Visible = false;
			}
			if (dgvUsers->Columns->Contains("department_id")) {
				dgvUsers->Columns["department_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedPersonId = 0;
			selectedAdminId = 0;
			txtFirstName->Clear();
			txtLastName->Clear();
			dtpDob->Value = DateTime(1990, 1, 1);
			if (cmbGender->Items->Count > 0) cmbGender->SelectedIndex = 0;
			txtNationality->Clear();
			txtEmail->Clear();
			txtPhone->Clear();
			txtPassword->Clear();
			if (cmbUserRole->Items->Count > 0) cmbUserRole->SelectedIndex = 0; // Admin
			if (cmbAccountStatus->Items->Count > 0) cmbAccountStatus->SelectedIndex = 0; // Active
			if (cmbDepartment->Items->Count > 0) cmbDepartment->SelectedIndex = 0; // (None)
			txtRoleOrPosition->Clear();
			if (cmbAccessLevel->Items->Count > 0) cmbAccessLevel->SelectedIndex = 0; // Full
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
				MessageBox::Show("Please enter an initial password for the new staff account.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (String::IsNullOrWhiteSpace(txtRoleOrPosition->Text)) {
				MessageBox::Show("Position Title is required.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (cmbGender->SelectedIndex < 0 ||
				cmbUserRole->SelectedIndex < 0 ||
				cmbAccountStatus->SelectedIndex < 0 ||
				cmbAccessLevel->SelectedIndex < 0 ||
				cmbEmploymentStatus->SelectedIndex < 0) {
				MessageBox::Show("Please select valid options for Gender, Role, Account Status, Access Level, and Employment Status.",
					"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		Object^ GetSelectedDepartmentParam() {
			if (!Utils::HasSelectedValue(cmbDepartment)) {
				return DBNull::Value;
			}
			int deptId = Convert::ToInt32(cmbDepartment->SelectedValue);
			if (deptId <= 0) {
				return DBNull::Value;
			}
			return deptId;
		}

		System::Void cmbUserRole_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
			if (selectedAdminId != 0) return;

			if (cmbUserRole->Text == "Admin") {
				cmbAccessLevel->Text = "Full";
			}
			else if (cmbUserRole->Text == "Registry") {
				cmbAccessLevel->Text = "Registry";
			}
			else if (cmbUserRole->Text == "Finance") {
				cmbAccessLevel->Text = "Finance";
			}
		}

		System::Void frmUsers_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadDepartments();
				ClearFields();
				LoadUsers("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load staff records. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadUsers(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search staff records. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadUsers("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh staff records. Please try again.");
			}
		}

		System::Void dgvUsers_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvUsers->Rows[e->RowIndex];
			selectedAdminId = Convert::ToInt32(row->Cells["admin_id"]->Value);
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
			cmbUserRole->Text = row->Cells["user_role"]->Value->ToString();
			cmbAccountStatus->Text = row->Cells["account_status"]->Value->ToString();

			if (row->Cells["department_id"]->Value != DBNull::Value) {
				cmbDepartment->SelectedValue = Convert::ToInt32(row->Cells["department_id"]->Value);
			}
			else {
				int noneId = 0;
				cmbDepartment->SelectedValue = noneId;
			}
			txtRoleOrPosition->Text = row->Cells["role_or_position"]->Value->ToString();
			cmbAccessLevel->Text = row->Cells["access_level"]->Value->ToString();
			cmbEmploymentStatus->Text = row->Cells["employment_status"]->Value->ToString();
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs(true)) return;

			try {
				// Insert person and fetch LAST_INSERT_ID() on the same connection
				String^ personSql =
					"INSERT INTO person (first_name, last_name, date_of_birth, gender, nationality, "
					"email, phone, password_hash, user_role, account_status) "
					"VALUES (@fn, @ln, @dob, @gender, @nat, @email, @phone, @pass, @role, @accStatus); "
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
				personCmd->Parameters->AddWithValue("@role", cmbUserRole->Text);
				personCmd->Parameters->AddWithValue("@accStatus", cmbAccountStatus->Text);

				DataTable^ idDt = DatabaseManager::ExecuteQuery(personCmd);
				int newPersonId = Convert::ToInt32(idDt->Rows[0]["new_id"]);

				String^ adminSql =
					"INSERT INTO admin (person_id, department_id, role_or_position, access_level, employment_status) "
					"VALUES (@pid, @deptId, @pos, @access, @empStatus)";

				MySqlCommand^ adminCmd = gcnew MySqlCommand(adminSql);
				adminCmd->Parameters->AddWithValue("@pid", newPersonId);
				adminCmd->Parameters->AddWithValue("@deptId", GetSelectedDepartmentParam());
				adminCmd->Parameters->AddWithValue("@pos", txtRoleOrPosition->Text->Trim());
				adminCmd->Parameters->AddWithValue("@access", cmbAccessLevel->Text);
				adminCmd->Parameters->AddWithValue("@empStatus", cmbEmploymentStatus->Text);

				DatabaseManager::ExecuteNonQuery(adminCmd);

				MessageBox::Show("Staff user added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadUsers("");
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to add the staff user right now. Please try again.",
					"A user with that email already exists.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while adding the staff user. Please try again.");
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedAdminId == 0 || selectedPersonId == 0) {
				MessageBox::Show("Select a staff user from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!ValidateInputs(false)) return;

			if (currentUser != nullptr && selectedPersonId == currentUser->PersonId &&
				cmbAccountStatus->Text != "Active") {
				MessageBox::Show("You cannot deactivate or suspend your own currently logged-in account.", "Not Allowed",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			try {
				bool updatePassword = !String::IsNullOrWhiteSpace(txtPassword->Text);
				String^ personSql = updatePassword
					? "UPDATE person SET first_name=@fn, last_name=@ln, date_of_birth=@dob, gender=@gender, "
					"nationality=@nat, email=@email, phone=@phone, password_hash=@pass, "
					"user_role=@role, account_status=@accStatus WHERE person_id=@pid"
					: "UPDATE person SET first_name=@fn, last_name=@ln, date_of_birth=@dob, gender=@gender, "
					"nationality=@nat, email=@email, phone=@phone, "
					"user_role=@role, account_status=@accStatus WHERE person_id=@pid";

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
				personCmd->Parameters->AddWithValue("@role", cmbUserRole->Text);
				personCmd->Parameters->AddWithValue("@accStatus", cmbAccountStatus->Text);
				personCmd->Parameters->AddWithValue("@pid", selectedPersonId);
				DatabaseManager::ExecuteNonQuery(personCmd);

				String^ adminSql =
					"UPDATE admin SET department_id=@deptId, role_or_position=@pos, "
					"access_level=@access, employment_status=@empStatus "
					"WHERE admin_id=@aid";

				MySqlCommand^ adminCmd = gcnew MySqlCommand(adminSql);
				adminCmd->Parameters->AddWithValue("@deptId", GetSelectedDepartmentParam());
				adminCmd->Parameters->AddWithValue("@pos", txtRoleOrPosition->Text->Trim());
				adminCmd->Parameters->AddWithValue("@access", cmbAccessLevel->Text);
				adminCmd->Parameters->AddWithValue("@empStatus", cmbEmploymentStatus->Text);
				adminCmd->Parameters->AddWithValue("@aid", selectedAdminId);
				DatabaseManager::ExecuteNonQuery(adminCmd);

				MessageBox::Show("Staff user updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadUsers(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the staff user right now. Please try again.",
					"That email is already used by another account.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while updating the staff user. Please try again.");
			}
		}

		System::Void btnDeactivate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedPersonId == 0) {
				MessageBox::Show("Select a staff user from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (currentUser != nullptr && selectedPersonId == currentUser->PersonId) {
				MessageBox::Show("You cannot deactivate your own currently logged-in account.", "Not Allowed",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Deactivate this staff user's login account?", "Confirm Deactivate",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"UPDATE person SET account_status = 'Inactive' WHERE person_id = @pid");
				cmd->Parameters->AddWithValue("@pid", selectedPersonId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Staff account deactivated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadUsers(txtSearch->Text->Trim());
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
