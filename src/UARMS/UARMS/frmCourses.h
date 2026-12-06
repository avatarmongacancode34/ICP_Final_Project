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

	public ref class frmCourses : public System::Windows::Forms::Form
	{
	private:
		int selectedCourseId;

	public:
		frmCourses(void)
		{
			InitializeComponent();
			selectedCourseId = 0;
		}

	protected:
		~frmCourses()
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
		System::Windows::Forms::DataGridView^ dgvCourses;

		// Inputs
		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cmbDepartment;
		System::Windows::Forms::Label^ lblCourseCode;
		System::Windows::Forms::TextBox^ txtCourseCode;
		System::Windows::Forms::Label^ lblCourseTitle;
		System::Windows::Forms::TextBox^ txtCourseTitle;
		System::Windows::Forms::Label^ lblCreditHours;
		System::Windows::Forms::NumericUpDown^ numCreditHours;
		System::Windows::Forms::Label^ lblAcademicLevel;
		System::Windows::Forms::ComboBox^ cmbAcademicLevel;
		System::Windows::Forms::Label^ lblDescription;
		System::Windows::Forms::TextBox^ txtDescription;
		System::Windows::Forms::CheckBox^ chkIsActive;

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
			this->dgvCourses = (gcnew System::Windows::Forms::DataGridView());

			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cmbDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblCourseCode = (gcnew System::Windows::Forms::Label());
			this->txtCourseCode = (gcnew System::Windows::Forms::TextBox());
			this->lblCourseTitle = (gcnew System::Windows::Forms::Label());
			this->txtCourseTitle = (gcnew System::Windows::Forms::TextBox());
			this->lblCreditHours = (gcnew System::Windows::Forms::Label());
			this->numCreditHours = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblAcademicLevel = (gcnew System::Windows::Forms::Label());
			this->cmbAcademicLevel = (gcnew System::Windows::Forms::ComboBox());
			this->lblDescription = (gcnew System::Windows::Forms::Label());
			this->txtDescription = (gcnew System::Windows::Forms::TextBox());
			this->chkIsActive = (gcnew System::Windows::Forms::CheckBox());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDeactivate = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCourses))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCreditHours))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmCourses::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmCourses::btnRefresh_Click);

			// DataGridView
			this->dgvCourses->AllowUserToAddRows = false;
			this->dgvCourses->AllowUserToDeleteRows = false;
			this->dgvCourses->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvCourses->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvCourses->Location = System::Drawing::Point(15, 52);
			this->dgvCourses->MultiSelect = false;
			this->dgvCourses->Name = L"dgvCourses";
			this->dgvCourses->ReadOnly = true;
			this->dgvCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvCourses->Size = System::Drawing::Size(580, 480);
			this->dgvCourses->TabIndex = 3;
			this->dgvCourses->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmCourses::dgvCourses_CellClick);

			// Inputs
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(610, 58);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Text = L"Department:";

			this->cmbDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDepartment->Location = System::Drawing::Point(740, 55);
			this->cmbDepartment->Name = L"cmbDepartment";
			this->cmbDepartment->Size = System::Drawing::Size(240, 28);
			this->cmbDepartment->TabIndex = 4;

			this->lblCourseCode->AutoSize = true;
			this->lblCourseCode->Location = System::Drawing::Point(610, 96);
			this->lblCourseCode->Name = L"lblCourseCode";
			this->lblCourseCode->Text = L"Course Code:";

			this->txtCourseCode->Location = System::Drawing::Point(740, 93);
			this->txtCourseCode->Name = L"txtCourseCode";
			this->txtCourseCode->Size = System::Drawing::Size(240, 26);
			this->txtCourseCode->TabIndex = 5;

			this->lblCourseTitle->AutoSize = true;
			this->lblCourseTitle->Location = System::Drawing::Point(610, 134);
			this->lblCourseTitle->Name = L"lblCourseTitle";
			this->lblCourseTitle->Text = L"Course Title:";

			this->txtCourseTitle->Location = System::Drawing::Point(740, 131);
			this->txtCourseTitle->Name = L"txtCourseTitle";
			this->txtCourseTitle->Size = System::Drawing::Size(240, 26);
			this->txtCourseTitle->TabIndex = 6;

			this->lblCreditHours->AutoSize = true;
			this->lblCreditHours->Location = System::Drawing::Point(610, 172);
			this->lblCreditHours->Name = L"lblCreditHours";
			this->lblCreditHours->Text = L"Credit Hours:";

			this->numCreditHours->Location = System::Drawing::Point(740, 169);
			this->numCreditHours->Maximum = System::Decimal(12);
			this->numCreditHours->Minimum = System::Decimal(1);
			this->numCreditHours->Name = L"numCreditHours";
			this->numCreditHours->Size = System::Drawing::Size(240, 26);
			this->numCreditHours->TabIndex = 7;
			this->numCreditHours->Value = System::Decimal(3);

			this->lblAcademicLevel->AutoSize = true;
			this->lblAcademicLevel->Location = System::Drawing::Point(610, 210);
			this->lblAcademicLevel->Name = L"lblAcademicLevel";
			this->lblAcademicLevel->Text = L"Academic Level:";

			this->cmbAcademicLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAcademicLevel->Items->AddRange(gcnew cli::array<System::Object^>(5) {
				L"100", L"200", L"300", L"400", L"500"
			});
			this->cmbAcademicLevel->Location = System::Drawing::Point(740, 207);
			this->cmbAcademicLevel->Name = L"cmbAcademicLevel";
			this->cmbAcademicLevel->Size = System::Drawing::Size(240, 28);
			this->cmbAcademicLevel->TabIndex = 8;

			this->lblDescription->AutoSize = true;
			this->lblDescription->Location = System::Drawing::Point(610, 248);
			this->lblDescription->Name = L"lblDescription";
			this->lblDescription->Text = L"Description:";

			this->txtDescription->Location = System::Drawing::Point(740, 245);
			this->txtDescription->Multiline = true;
			this->txtDescription->Name = L"txtDescription";
			this->txtDescription->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->txtDescription->Size = System::Drawing::Size(240, 100);
			this->txtDescription->TabIndex = 9;

			this->chkIsActive->AutoSize = true;
			this->chkIsActive->Checked = true;
			this->chkIsActive->Location = System::Drawing::Point(740, 358);
			this->chkIsActive->Name = L"chkIsActive";
			this->chkIsActive->Text = L"Course is Active";
			this->chkIsActive->UseVisualStyleBackColor = true;
			this->chkIsActive->TabIndex = 10;

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(610, 405);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(180, 34);
			this->btnAdd->TabIndex = 11;
			this->btnAdd->Text = L"Add Course";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmCourses::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(800, 405);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(180, 34);
			this->btnUpdate->TabIndex = 12;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmCourses::btnUpdate_Click);

			this->btnDeactivate->Location = System::Drawing::Point(610, 450);
			this->btnDeactivate->Name = L"btnDeactivate";
			this->btnDeactivate->Size = System::Drawing::Size(180, 34);
			this->btnDeactivate->TabIndex = 13;
			this->btnDeactivate->Text = L"Deactivate";
			this->btnDeactivate->UseVisualStyleBackColor = true;
			this->btnDeactivate->Click += gcnew System::EventHandler(this, &frmCourses::btnDeactivate_Click);

			this->btnClear->Location = System::Drawing::Point(800, 450);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(180, 34);
			this->btnClear->TabIndex = 14;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmCourses::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1000, 550);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDeactivate);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->chkIsActive);
			this->Controls->Add(this->txtDescription);
			this->Controls->Add(this->lblDescription);
			this->Controls->Add(this->cmbAcademicLevel);
			this->Controls->Add(this->lblAcademicLevel);
			this->Controls->Add(this->numCreditHours);
			this->Controls->Add(this->lblCreditHours);
			this->Controls->Add(this->txtCourseTitle);
			this->Controls->Add(this->lblCourseTitle);
			this->Controls->Add(this->txtCourseCode);
			this->Controls->Add(this->lblCourseCode);
			this->Controls->Add(this->cmbDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->dgvCourses);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Courses";
			this->Load += gcnew System::EventHandler(this, &frmCourses::frmCourses_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCourses))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCreditHours))->EndInit();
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

		void LoadCourses(String^ searchTerm) {
			String^ query =
				"SELECT c.course_id, c.department_id, c.course_code, c.course_title, "
				"d.department_name, c.credit_hours, c.academic_level, c.is_active, c.description "
				"FROM course c "
				"INNER JOIN department d ON c.department_id = d.department_id "
				"WHERE (@search = '' OR c.course_code LIKE @like OR c.course_title LIKE @like "
				"OR d.department_name LIKE @like OR COALESCE(c.academic_level, '') LIKE @like) "
				"ORDER BY c.course_code ASC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvCourses->DataSource = dt;

			if (dgvCourses->Columns->Contains("department_id")) {
				dgvCourses->Columns["department_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedCourseId = 0;
			if (cmbDepartment->Items->Count > 0) cmbDepartment->SelectedIndex = 0;
			txtCourseCode->Clear();
			txtCourseTitle->Clear();
			numCreditHours->Value = System::Decimal(3);
			if (cmbAcademicLevel->Items->Count > 0) cmbAcademicLevel->SelectedIndex = 0;
			txtDescription->Clear();
			chkIsActive->Checked = true;
		}

		bool ValidateInputs() {
			if (!Utils::HasSelectedValue(cmbDepartment)) {
				MessageBox::Show("Please select a department.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (String::IsNullOrWhiteSpace(txtCourseCode->Text) ||
				String::IsNullOrWhiteSpace(txtCourseTitle->Text)) {
				MessageBox::Show("Course Code and Course Title are required.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (Convert::ToInt32(numCreditHours->Value) <= 0) {
				MessageBox::Show("Credit Hours must be greater than 0.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (cmbAcademicLevel->SelectedIndex < 0) {
				MessageBox::Show("Please select an academic level.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		System::Void frmCourses_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadDepartments();
				ClearFields();
				LoadCourses("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load courses. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadCourses(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search courses. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadDepartments();
				LoadCourses("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh courses. Please try again.");
			}
		}

		System::Void dgvCourses_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvCourses->Rows[e->RowIndex];
			selectedCourseId = Convert::ToInt32(row->Cells["course_id"]->Value);
			cmbDepartment->SelectedValue = Convert::ToInt32(row->Cells["department_id"]->Value);
			txtCourseCode->Text = row->Cells["course_code"]->Value->ToString();
			txtCourseTitle->Text = row->Cells["course_title"]->Value->ToString();
			numCreditHours->Value = Convert::ToDecimal(row->Cells["credit_hours"]->Value);
			cmbAcademicLevel->Text = row->Cells["academic_level"]->Value->ToString();
			txtDescription->Text = row->Cells["description"]->Value->ToString();
			if (row->Cells["is_active"]->Value != DBNull::Value) {
				chkIsActive->Checked = Convert::ToBoolean(row->Cells["is_active"]->Value);
			}
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs()) return;

			try {
				String^ sql =
					"INSERT INTO course (department_id, course_code, course_title, credit_hours, "
					"description, academic_level, is_active) "
					"VALUES (@deptId, @code, @title, @credits, @desc, @level, @active)";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@deptId", Convert::ToInt32(cmbDepartment->SelectedValue));
				cmd->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim()->ToUpper());
				cmd->Parameters->AddWithValue("@title", txtCourseTitle->Text->Trim());
				cmd->Parameters->AddWithValue("@credits", Convert::ToInt32(numCreditHours->Value));
				cmd->Parameters->AddWithValue("@desc", txtDescription->Text->Trim());
				cmd->Parameters->AddWithValue("@level", cmbAcademicLevel->Text);
				cmd->Parameters->AddWithValue("@active", chkIsActive->Checked);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Course added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadCourses("");
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to add the course right now. Please try again.",
					"A course with that code already exists.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while adding the course. Please try again.");
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedCourseId == 0) {
				MessageBox::Show("Select a course from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!ValidateInputs()) return;

			try {
				String^ sql =
					"UPDATE course SET department_id=@deptId, course_code=@code, course_title=@title, "
					"credit_hours=@credits, description=@desc, academic_level=@level, is_active=@active "
					"WHERE course_id=@id";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@deptId", Convert::ToInt32(cmbDepartment->SelectedValue));
				cmd->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim()->ToUpper());
				cmd->Parameters->AddWithValue("@title", txtCourseTitle->Text->Trim());
				cmd->Parameters->AddWithValue("@credits", Convert::ToInt32(numCreditHours->Value));
				cmd->Parameters->AddWithValue("@desc", txtDescription->Text->Trim());
				cmd->Parameters->AddWithValue("@level", cmbAcademicLevel->Text);
				cmd->Parameters->AddWithValue("@active", chkIsActive->Checked);
				cmd->Parameters->AddWithValue("@id", selectedCourseId);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Course updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadCourses(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the course right now. Please try again.",
					"That course code is already used.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while updating the course. Please try again.");
			}
		}

		System::Void btnDeactivate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedCourseId == 0) {
				MessageBox::Show("Select a course from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Deactivate this course so students can no longer register for it?",
				"Confirm Deactivate", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE course SET is_active = FALSE WHERE course_id = @id");
				cmd->Parameters->AddWithValue("@id", selectedCourseId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Course deactivated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadCourses(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to deactivate the course right now. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
