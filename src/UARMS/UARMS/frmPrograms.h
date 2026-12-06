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

	public ref class frmPrograms : public System::Windows::Forms::Form
	{
	private:
		int selectedProgramId;

	public:
		frmPrograms(void)
		{
			InitializeComponent();
			selectedProgramId = 0;
		}

	protected:
		~frmPrograms()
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
		System::Windows::Forms::DataGridView^ dgvPrograms;

		// Inputs
		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cmbDepartment;
		System::Windows::Forms::Label^ lblProgramCode;
		System::Windows::Forms::TextBox^ txtProgramCode;
		System::Windows::Forms::Label^ lblProgramName;
		System::Windows::Forms::TextBox^ txtProgramName;
		System::Windows::Forms::Label^ lblDegreeType;
		System::Windows::Forms::ComboBox^ cmbDegreeType;
		System::Windows::Forms::Label^ lblDurationYears;
		System::Windows::Forms::NumericUpDown^ numDurationYears;
		System::Windows::Forms::Label^ lblTotalCredits;
		System::Windows::Forms::NumericUpDown^ numTotalCredits;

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
			this->dgvPrograms = (gcnew System::Windows::Forms::DataGridView());

			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cmbDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblProgramCode = (gcnew System::Windows::Forms::Label());
			this->txtProgramCode = (gcnew System::Windows::Forms::TextBox());
			this->lblProgramName = (gcnew System::Windows::Forms::Label());
			this->txtProgramName = (gcnew System::Windows::Forms::TextBox());
			this->lblDegreeType = (gcnew System::Windows::Forms::Label());
			this->cmbDegreeType = (gcnew System::Windows::Forms::ComboBox());
			this->lblDurationYears = (gcnew System::Windows::Forms::Label());
			this->numDurationYears = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblTotalCredits = (gcnew System::Windows::Forms::Label());
			this->numTotalCredits = (gcnew System::Windows::Forms::NumericUpDown());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPrograms))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numDurationYears))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numTotalCredits))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmPrograms::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmPrograms::btnRefresh_Click);

			// DataGridView
			this->dgvPrograms->AllowUserToAddRows = false;
			this->dgvPrograms->AllowUserToDeleteRows = false;
			this->dgvPrograms->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvPrograms->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvPrograms->Location = System::Drawing::Point(15, 52);
			this->dgvPrograms->MultiSelect = false;
			this->dgvPrograms->Name = L"dgvPrograms";
			this->dgvPrograms->ReadOnly = true;
			this->dgvPrograms->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvPrograms->Size = System::Drawing::Size(580, 450);
			this->dgvPrograms->TabIndex = 3;
			this->dgvPrograms->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmPrograms::dgvPrograms_CellClick);

			// Inputs
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(610, 58);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Text = L"Department:";

			this->cmbDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDepartment->Location = System::Drawing::Point(745, 55);
			this->cmbDepartment->Name = L"cmbDepartment";
			this->cmbDepartment->Size = System::Drawing::Size(235, 28);
			this->cmbDepartment->TabIndex = 4;

			this->lblProgramCode->AutoSize = true;
			this->lblProgramCode->Location = System::Drawing::Point(610, 96);
			this->lblProgramCode->Name = L"lblProgramCode";
			this->lblProgramCode->Text = L"Program Code:";

			this->txtProgramCode->Location = System::Drawing::Point(745, 93);
			this->txtProgramCode->Name = L"txtProgramCode";
			this->txtProgramCode->Size = System::Drawing::Size(235, 26);
			this->txtProgramCode->TabIndex = 5;

			this->lblProgramName->AutoSize = true;
			this->lblProgramName->Location = System::Drawing::Point(610, 134);
			this->lblProgramName->Name = L"lblProgramName";
			this->lblProgramName->Text = L"Program Name:";

			this->txtProgramName->Location = System::Drawing::Point(745, 131);
			this->txtProgramName->Name = L"txtProgramName";
			this->txtProgramName->Size = System::Drawing::Size(235, 26);
			this->txtProgramName->TabIndex = 6;

			this->lblDegreeType->AutoSize = true;
			this->lblDegreeType->Location = System::Drawing::Point(610, 172);
			this->lblDegreeType->Name = L"lblDegreeType";
			this->lblDegreeType->Text = L"Degree Type:";

			this->cmbDegreeType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDegreeType->Items->AddRange(gcnew cli::array<System::Object^>(6) {
				L"BSc", L"BA", L"BBA", L"MSc", L"MBA", L"PhD"
			});
			this->cmbDegreeType->Location = System::Drawing::Point(745, 169);
			this->cmbDegreeType->Name = L"cmbDegreeType";
			this->cmbDegreeType->Size = System::Drawing::Size(235, 28);
			this->cmbDegreeType->TabIndex = 7;

			this->lblDurationYears->AutoSize = true;
			this->lblDurationYears->Location = System::Drawing::Point(610, 212);
			this->lblDurationYears->Name = L"lblDurationYears";
			this->lblDurationYears->Text = L"Duration (Years):";

			this->numDurationYears->Location = System::Drawing::Point(745, 209);
			this->numDurationYears->Maximum = System::Decimal(10);
			this->numDurationYears->Minimum = System::Decimal(1);
			this->numDurationYears->Name = L"numDurationYears";
			this->numDurationYears->Size = System::Drawing::Size(235, 26);
			this->numDurationYears->TabIndex = 8;
			this->numDurationYears->Value = System::Decimal(4);

			this->lblTotalCredits->AutoSize = true;
			this->lblTotalCredits->Location = System::Drawing::Point(610, 250);
			this->lblTotalCredits->Name = L"lblTotalCredits";
			this->lblTotalCredits->Text = L"Total Credits:";

			this->numTotalCredits->Location = System::Drawing::Point(745, 247);
			this->numTotalCredits->Maximum = System::Decimal(300);
			this->numTotalCredits->Minimum = System::Decimal(15);
			this->numTotalCredits->Name = L"numTotalCredits";
			this->numTotalCredits->Size = System::Drawing::Size(235, 26);
			this->numTotalCredits->TabIndex = 9;
			this->numTotalCredits->Value = System::Decimal(120);

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(610, 305);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(180, 34);
			this->btnAdd->TabIndex = 10;
			this->btnAdd->Text = L"Add Program";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmPrograms::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(800, 305);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(180, 34);
			this->btnUpdate->TabIndex = 11;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmPrograms::btnUpdate_Click);

			this->btnDelete->Location = System::Drawing::Point(610, 350);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(180, 34);
			this->btnDelete->TabIndex = 12;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmPrograms::btnDelete_Click);

			this->btnClear->Location = System::Drawing::Point(800, 350);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(180, 34);
			this->btnClear->TabIndex = 13;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmPrograms::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1000, 520);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->numTotalCredits);
			this->Controls->Add(this->lblTotalCredits);
			this->Controls->Add(this->numDurationYears);
			this->Controls->Add(this->lblDurationYears);
			this->Controls->Add(this->cmbDegreeType);
			this->Controls->Add(this->lblDegreeType);
			this->Controls->Add(this->txtProgramName);
			this->Controls->Add(this->lblProgramName);
			this->Controls->Add(this->txtProgramCode);
			this->Controls->Add(this->lblProgramCode);
			this->Controls->Add(this->cmbDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->dgvPrograms);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmPrograms";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Programs";
			this->Load += gcnew System::EventHandler(this, &frmPrograms::frmPrograms_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPrograms))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numDurationYears))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numTotalCredits))->EndInit();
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

		void LoadPrograms(String^ searchTerm) {
			String^ query =
				"SELECT pr.program_id, pr.department_id, pr.program_code, pr.program_name, "
				"d.department_name, pr.degree_type, pr.duration_years, pr.total_credits_required "
				"FROM program pr "
				"INNER JOIN department d ON pr.department_id = d.department_id "
				"WHERE (@search = '' OR pr.program_name LIKE @like OR pr.program_code LIKE @like "
				"OR pr.degree_type LIKE @like OR d.department_name LIKE @like) "
				"ORDER BY pr.program_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvPrograms->DataSource = dt;

			if (dgvPrograms->Columns->Contains("department_id")) {
				dgvPrograms->Columns["department_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedProgramId = 0;
			if (cmbDepartment->Items->Count > 0) cmbDepartment->SelectedIndex = 0;
			txtProgramCode->Clear();
			txtProgramName->Clear();
			if (cmbDegreeType->Items->Count > 0) cmbDegreeType->SelectedIndex = 0;
			numDurationYears->Value = System::Decimal(4);
			numTotalCredits->Value = System::Decimal(120);
		}

		bool ValidateInputs() {
			if (!Utils::HasSelectedValue(cmbDepartment)) {
				MessageBox::Show("Please select a department.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (String::IsNullOrWhiteSpace(txtProgramCode->Text) ||
				String::IsNullOrWhiteSpace(txtProgramName->Text) ||
				cmbDegreeType->SelectedIndex < 0 ||
				String::IsNullOrWhiteSpace(cmbDegreeType->Text)) {
				MessageBox::Show("Program Code, Program Name, and Degree Type are required.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (Convert::ToInt32(numDurationYears->Value) <= 0 ||
				Convert::ToInt32(numTotalCredits->Value) <= 0) {
				MessageBox::Show("Duration and Total Credits must be greater than 0.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		System::Void frmPrograms_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadDepartments();
				ClearFields();
				LoadPrograms("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load programs. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadPrograms(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search programs. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadDepartments();
				LoadPrograms("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh programs. Please try again.");
			}
		}

		System::Void dgvPrograms_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvPrograms->Rows[e->RowIndex];
			selectedProgramId = Convert::ToInt32(row->Cells["program_id"]->Value);
			cmbDepartment->SelectedValue = Convert::ToInt32(row->Cells["department_id"]->Value);
			txtProgramCode->Text = row->Cells["program_code"]->Value->ToString();
			txtProgramName->Text = row->Cells["program_name"]->Value->ToString();
			cmbDegreeType->Text = row->Cells["degree_type"]->Value->ToString();
			numDurationYears->Value = Convert::ToDecimal(row->Cells["duration_years"]->Value);
			numTotalCredits->Value = Convert::ToDecimal(row->Cells["total_credits_required"]->Value);
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs()) return;

			try {
				String^ sql =
					"INSERT INTO program (department_id, program_name, program_code, degree_type, "
					"duration_years, total_credits_required) "
					"VALUES (@deptId, @name, @code, @degree, @years, @credits)";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@deptId", Convert::ToInt32(cmbDepartment->SelectedValue));
				cmd->Parameters->AddWithValue("@name", txtProgramName->Text->Trim());
				cmd->Parameters->AddWithValue("@code", txtProgramCode->Text->Trim()->ToUpper());
				cmd->Parameters->AddWithValue("@degree", cmbDegreeType->Text);
				cmd->Parameters->AddWithValue("@years", Convert::ToInt32(numDurationYears->Value));
				cmd->Parameters->AddWithValue("@credits", Convert::ToInt32(numTotalCredits->Value));

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Program added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadPrograms("");
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to add the program right now. Please try again.",
					"A program with that code already exists.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while adding the program. Please try again.");
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedProgramId == 0) {
				MessageBox::Show("Select a program from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!ValidateInputs()) return;

			try {
				String^ sql =
					"UPDATE program SET department_id=@deptId, program_name=@name, program_code=@code, "
					"degree_type=@degree, duration_years=@years, total_credits_required=@credits "
					"WHERE program_id=@id";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@deptId", Convert::ToInt32(cmbDepartment->SelectedValue));
				cmd->Parameters->AddWithValue("@name", txtProgramName->Text->Trim());
				cmd->Parameters->AddWithValue("@code", txtProgramCode->Text->Trim()->ToUpper());
				cmd->Parameters->AddWithValue("@degree", cmbDegreeType->Text);
				cmd->Parameters->AddWithValue("@years", Convert::ToInt32(numDurationYears->Value));
				cmd->Parameters->AddWithValue("@credits", Convert::ToInt32(numTotalCredits->Value));
				cmd->Parameters->AddWithValue("@id", selectedProgramId);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Program updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadPrograms(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the program right now. Please try again.",
					"That program code is already used.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while updating the program. Please try again.");
			}
		}

		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedProgramId == 0) {
				MessageBox::Show("Select a program from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Delete this program? (Blocked if students are enrolled in it.)",
				"Confirm Delete", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM program WHERE program_id = @id");
				cmd->Parameters->AddWithValue("@id", selectedProgramId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Program deleted.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadPrograms(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to delete the program right now. Please try again.",
					nullptr, "Cannot delete this program because students are linked to it.");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while deleting the program. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
