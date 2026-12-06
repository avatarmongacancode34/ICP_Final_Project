#pragma once

#include "core/DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmDepartments : public System::Windows::Forms::Form
	{
	private:
		int selectedDepartmentId;

	public:
		frmDepartments(void)
		{
			InitializeComponent();
			selectedDepartmentId = 0;
		}

	protected:
		~frmDepartments()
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
		System::Windows::Forms::DataGridView^ dgvDepartments;

		// Inputs
		System::Windows::Forms::Label^ lblDeptCode;
		System::Windows::Forms::TextBox^ txtDeptCode;
		System::Windows::Forms::Label^ lblDeptName;
		System::Windows::Forms::TextBox^ txtDeptName;
		System::Windows::Forms::Label^ lblHod;
		System::Windows::Forms::ComboBox^ cmbHod;
		System::Windows::Forms::Label^ lblOfficeLocation;
		System::Windows::Forms::TextBox^ txtOfficeLocation;

		// Action buttons
		System::Windows::Forms::Button^ btnAdd;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnClear;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->dgvDepartments = (gcnew System::Windows::Forms::DataGridView());

			this->lblDeptCode = (gcnew System::Windows::Forms::Label());
			this->txtDeptCode = (gcnew System::Windows::Forms::TextBox());
			this->lblDeptName = (gcnew System::Windows::Forms::Label());
			this->txtDeptName = (gcnew System::Windows::Forms::TextBox());
			this->lblHod = (gcnew System::Windows::Forms::Label());
			this->cmbHod = (gcnew System::Windows::Forms::ComboBox());
			this->lblOfficeLocation = (gcnew System::Windows::Forms::Label());
			this->txtOfficeLocation = (gcnew System::Windows::Forms::TextBox());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDepartments))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmDepartments::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmDepartments::btnRefresh_Click);

			// DataGridView
			this->dgvDepartments->AllowUserToAddRows = false;
			this->dgvDepartments->AllowUserToDeleteRows = false;
			this->dgvDepartments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvDepartments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvDepartments->Location = System::Drawing::Point(15, 52);
			this->dgvDepartments->MultiSelect = false;
			this->dgvDepartments->Name = L"dgvDepartments";
			this->dgvDepartments->ReadOnly = true;
			this->dgvDepartments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvDepartments->Size = System::Drawing::Size(560, 440);
			this->dgvDepartments->TabIndex = 3;
			this->dgvDepartments->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmDepartments::dgvDepartments_CellClick);

			// Inputs
			this->lblDeptCode->AutoSize = true;
			this->lblDeptCode->Location = System::Drawing::Point(595, 58);
			this->lblDeptCode->Name = L"lblDeptCode";
			this->lblDeptCode->Text = L"Dept. Code:";

			this->txtDeptCode->Location = System::Drawing::Point(725, 55);
			this->txtDeptCode->Name = L"txtDeptCode";
			this->txtDeptCode->Size = System::Drawing::Size(230, 26);
			this->txtDeptCode->TabIndex = 4;

			this->lblDeptName->AutoSize = true;
			this->lblDeptName->Location = System::Drawing::Point(595, 96);
			this->lblDeptName->Name = L"lblDeptName";
			this->lblDeptName->Text = L"Dept. Name:";

			this->txtDeptName->Location = System::Drawing::Point(725, 93);
			this->txtDeptName->Name = L"txtDeptName";
			this->txtDeptName->Size = System::Drawing::Size(230, 26);
			this->txtDeptName->TabIndex = 5;

			this->lblHod->AutoSize = true;
			this->lblHod->Location = System::Drawing::Point(595, 134);
			this->lblHod->Name = L"lblHod";
			this->lblHod->Text = L"Head of Dept.:";

			this->cmbHod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbHod->Location = System::Drawing::Point(725, 131);
			this->cmbHod->Name = L"cmbHod";
			this->cmbHod->Size = System::Drawing::Size(230, 28);
			this->cmbHod->TabIndex = 6;

			this->lblOfficeLocation->AutoSize = true;
			this->lblOfficeLocation->Location = System::Drawing::Point(595, 174);
			this->lblOfficeLocation->Name = L"lblOfficeLocation";
			this->lblOfficeLocation->Text = L"Office Location:";

			this->txtOfficeLocation->Location = System::Drawing::Point(725, 171);
			this->txtOfficeLocation->Name = L"txtOfficeLocation";
			this->txtOfficeLocation->Size = System::Drawing::Size(230, 26);
			this->txtOfficeLocation->TabIndex = 7;

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(595, 230);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(172, 34);
			this->btnAdd->TabIndex = 8;
			this->btnAdd->Text = L"Add Department";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmDepartments::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(783, 230);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(172, 34);
			this->btnUpdate->TabIndex = 9;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmDepartments::btnUpdate_Click);

			this->btnDelete->Location = System::Drawing::Point(595, 276);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(172, 34);
			this->btnDelete->TabIndex = 10;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmDepartments::btnDelete_Click);

			this->btnClear->Location = System::Drawing::Point(783, 276);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(172, 34);
			this->btnClear->TabIndex = 11;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmDepartments::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(975, 510);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->txtOfficeLocation);
			this->Controls->Add(this->lblOfficeLocation);
			this->Controls->Add(this->cmbHod);
			this->Controls->Add(this->lblHod);
			this->Controls->Add(this->txtDeptName);
			this->Controls->Add(this->lblDeptName);
			this->Controls->Add(this->txtDeptCode);
			this->Controls->Add(this->lblDeptCode);
			this->Controls->Add(this->dgvDepartments);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmDepartments";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Departments";
			this->Load += gcnew System::EventHandler(this, &frmDepartments::frmDepartments_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDepartments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadFacultyChoices() {
			String^ query =
				"SELECT f.faculty_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name "
				"FROM faculty f "
				"INNER JOIN person p ON f.person_id = p.person_id "
				"ORDER BY p.first_name, p.last_name";
			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);

			DataRow^ noneRow = dt->NewRow();
			int noneId = 0;
			noneRow["faculty_id"] = noneId;
			noneRow["full_name"] = "(None)";
			dt->Rows->InsertAt(noneRow, 0);

			cmbHod->DataSource = dt;
			cmbHod->DisplayMember = "full_name";
			cmbHod->ValueMember = "faculty_id";
		}

		void LoadDepartments(String^ searchTerm) {
			String^ query =
				"SELECT d.department_id, d.department_code, d.department_name, "
				"d.head_of_department_id, "
				"COALESCE(CONCAT(p.first_name, ' ', p.last_name), '') AS head_of_department, "
				"d.office_location "
				"FROM department d "
				"LEFT JOIN faculty f ON d.head_of_department_id = f.faculty_id "
				"LEFT JOIN person p ON f.person_id = p.person_id "
				"WHERE (@search = '' OR d.department_name LIKE @like "
				"OR d.department_code LIKE @like OR COALESCE(d.office_location, '') LIKE @like) "
				"ORDER BY d.department_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvDepartments->DataSource = dt;

			if (dgvDepartments->Columns->Contains("head_of_department_id")) {
				dgvDepartments->Columns["head_of_department_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedDepartmentId = 0;
			txtDeptCode->Clear();
			txtDeptName->Clear();
			if (cmbHod->Items->Count > 0) cmbHod->SelectedIndex = 0;
			txtOfficeLocation->Clear();
		}

		bool ValidateInputs() {
			if (String::IsNullOrWhiteSpace(txtDeptCode->Text) ||
				String::IsNullOrWhiteSpace(txtDeptName->Text)) {
				MessageBox::Show("Department Code and Department Name are required.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		Object^ GetSelectedHodParam() {
			if (cmbHod->SelectedValue == nullptr || cmbHod->SelectedValue == DBNull::Value) {
				return DBNull::Value;
			}
			int hodId = Convert::ToInt32(cmbHod->SelectedValue);
			if (hodId <= 0) {
				return DBNull::Value;
			}
			return hodId;
		}

		System::Void frmDepartments_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadFacultyChoices();
				ClearFields();
				LoadDepartments("");
			}
			catch (Exception^ ex) {
				MessageBox::Show("Failed to load departments: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadDepartments(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				MessageBox::Show("Search failed: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadFacultyChoices();
				LoadDepartments("");
			}
			catch (Exception^ ex) {
				MessageBox::Show("Refresh failed: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::Void dgvDepartments_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvDepartments->Rows[e->RowIndex];
			selectedDepartmentId = Convert::ToInt32(row->Cells["department_id"]->Value);
			txtDeptCode->Text = row->Cells["department_code"]->Value->ToString();
			txtDeptName->Text = row->Cells["department_name"]->Value->ToString();
			if (row->Cells["head_of_department_id"]->Value != DBNull::Value) {
				cmbHod->SelectedValue = Convert::ToInt32(row->Cells["head_of_department_id"]->Value);
			}
			else {
				int noneId = 0;
				cmbHod->SelectedValue = noneId;
			}
			txtOfficeLocation->Text = row->Cells["office_location"]->Value->ToString();
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs()) return;

			try {
				String^ sql =
					"INSERT INTO department (department_name, department_code, head_of_department_id, office_location) "
					"VALUES (@name, @code, @hod, @office)";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@name", txtDeptName->Text->Trim());
				cmd->Parameters->AddWithValue("@code", txtDeptCode->Text->Trim()->ToUpper());
				cmd->Parameters->AddWithValue("@hod", GetSelectedHodParam());
				cmd->Parameters->AddWithValue("@office", txtOfficeLocation->Text->Trim());

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Department added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadDepartments("");
			}
			catch (MySqlException^ ex) {
				if (ex->Number == 1062) {
					MessageBox::Show("A department with that name or code already exists.", "Duplicate Department",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MessageBox::Show("Database error: " + ex->Message, "Error",
						MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error adding department: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedDepartmentId == 0) {
				MessageBox::Show("Select a department from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!ValidateInputs()) return;

			try {
				String^ sql =
					"UPDATE department SET department_name=@name, department_code=@code, "
					"head_of_department_id=@hod, office_location=@office WHERE department_id=@id";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@name", txtDeptName->Text->Trim());
				cmd->Parameters->AddWithValue("@code", txtDeptCode->Text->Trim()->ToUpper());
				cmd->Parameters->AddWithValue("@hod", GetSelectedHodParam());
				cmd->Parameters->AddWithValue("@office", txtOfficeLocation->Text->Trim());
				cmd->Parameters->AddWithValue("@id", selectedDepartmentId);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Department updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadDepartments(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				if (ex->Number == 1062) {
					MessageBox::Show("That department name or code is already used.", "Duplicate Department",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MessageBox::Show("Database error: " + ex->Message, "Error",
						MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error updating department: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedDepartmentId == 0) {
				MessageBox::Show("Select a department from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Delete this department? (Blocked if programs, courses, or faculty belong to it.)",
				"Confirm Delete", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM department WHERE department_id = @id");
				cmd->Parameters->AddWithValue("@id", selectedDepartmentId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Department deleted.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadDepartments(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				if (ex->Number == 1451) {
					MessageBox::Show("Cannot delete this department because programs, courses, or faculty are linked to it.",
						"Delete Restricted", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				}
				else {
					MessageBox::Show("Database error: " + ex->Message, "Error",
						MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error deleting department: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
