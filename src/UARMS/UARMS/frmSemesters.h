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

	public ref class frmSemesters : public System::Windows::Forms::Form
	{
	private:
		int selectedSemesterId;

	public:
		frmSemesters(void)
		{
			InitializeComponent();
			selectedSemesterId = 0;
		}

	protected:
		~frmSemesters()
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
		System::Windows::Forms::DataGridView^ dgvSemesters;

		// Inputs
		System::Windows::Forms::Label^ lblAcademicYear;
		System::Windows::Forms::TextBox^ txtAcademicYear;
		System::Windows::Forms::Label^ lblSemesterName;
		System::Windows::Forms::ComboBox^ cmbSemesterName;
		System::Windows::Forms::Label^ lblStartDate;
		System::Windows::Forms::DateTimePicker^ dtpStartDate;
		System::Windows::Forms::Label^ lblEndDate;
		System::Windows::Forms::DateTimePicker^ dtpEndDate;
		System::Windows::Forms::Label^ lblRegDeadline;
		System::Windows::Forms::DateTimePicker^ dtpRegDeadline;
		System::Windows::Forms::CheckBox^ chkIsCurrent;

		// Action buttons
		System::Windows::Forms::Button^ btnAdd;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnSetCurrent;
		System::Windows::Forms::Button^ btnClear;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->dgvSemesters = (gcnew System::Windows::Forms::DataGridView());

			this->lblAcademicYear = (gcnew System::Windows::Forms::Label());
			this->txtAcademicYear = (gcnew System::Windows::Forms::TextBox());
			this->lblSemesterName = (gcnew System::Windows::Forms::Label());
			this->cmbSemesterName = (gcnew System::Windows::Forms::ComboBox());
			this->lblStartDate = (gcnew System::Windows::Forms::Label());
			this->dtpStartDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblEndDate = (gcnew System::Windows::Forms::Label());
			this->dtpEndDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblRegDeadline = (gcnew System::Windows::Forms::Label());
			this->dtpRegDeadline = (gcnew System::Windows::Forms::DateTimePicker());
			this->chkIsCurrent = (gcnew System::Windows::Forms::CheckBox());

			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnSetCurrent = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSemesters))->BeginInit();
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
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmSemesters::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(445, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmSemesters::btnRefresh_Click);

			// DataGridView
			this->dgvSemesters->AllowUserToAddRows = false;
			this->dgvSemesters->AllowUserToDeleteRows = false;
			this->dgvSemesters->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvSemesters->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvSemesters->Location = System::Drawing::Point(15, 52);
			this->dgvSemesters->MultiSelect = false;
			this->dgvSemesters->Name = L"dgvSemesters";
			this->dgvSemesters->ReadOnly = true;
			this->dgvSemesters->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvSemesters->Size = System::Drawing::Size(570, 440);
			this->dgvSemesters->TabIndex = 3;
			this->dgvSemesters->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmSemesters::dgvSemesters_CellClick);

			// Inputs
			this->lblAcademicYear->AutoSize = true;
			this->lblAcademicYear->Location = System::Drawing::Point(600, 58);
			this->lblAcademicYear->Name = L"lblAcademicYear";
			this->lblAcademicYear->Text = L"Academic Year:";

			this->txtAcademicYear->Location = System::Drawing::Point(745, 55);
			this->txtAcademicYear->Name = L"txtAcademicYear";
			this->txtAcademicYear->Size = System::Drawing::Size(225, 26);
			this->txtAcademicYear->TabIndex = 4;

			this->lblSemesterName->AutoSize = true;
			this->lblSemesterName->Location = System::Drawing::Point(600, 96);
			this->lblSemesterName->Name = L"lblSemesterName";
			this->lblSemesterName->Text = L"Semester Name:";

			this->cmbSemesterName->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemesterName->Items->AddRange(gcnew cli::array<System::Object^>(5) {
				L"Fall", L"Spring", L"Summer", L"Semester 1", L"Semester 2"
			});
			this->cmbSemesterName->Location = System::Drawing::Point(745, 93);
			this->cmbSemesterName->Name = L"cmbSemesterName";
			this->cmbSemesterName->Size = System::Drawing::Size(225, 28);
			this->cmbSemesterName->TabIndex = 5;

			this->lblStartDate->AutoSize = true;
			this->lblStartDate->Location = System::Drawing::Point(600, 136);
			this->lblStartDate->Name = L"lblStartDate";
			this->lblStartDate->Text = L"Start Date:";

			this->dtpStartDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpStartDate->Location = System::Drawing::Point(745, 133);
			this->dtpStartDate->Name = L"dtpStartDate";
			this->dtpStartDate->Size = System::Drawing::Size(225, 26);
			this->dtpStartDate->TabIndex = 6;

			this->lblEndDate->AutoSize = true;
			this->lblEndDate->Location = System::Drawing::Point(600, 174);
			this->lblEndDate->Name = L"lblEndDate";
			this->lblEndDate->Text = L"End Date:";

			this->dtpEndDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpEndDate->Location = System::Drawing::Point(745, 171);
			this->dtpEndDate->Name = L"dtpEndDate";
			this->dtpEndDate->Size = System::Drawing::Size(225, 26);
			this->dtpEndDate->TabIndex = 7;

			this->lblRegDeadline->AutoSize = true;
			this->lblRegDeadline->Location = System::Drawing::Point(600, 212);
			this->lblRegDeadline->Name = L"lblRegDeadline";
			this->lblRegDeadline->Text = L"Reg. Deadline:";

			this->dtpRegDeadline->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpRegDeadline->Location = System::Drawing::Point(745, 209);
			this->dtpRegDeadline->Name = L"dtpRegDeadline";
			this->dtpRegDeadline->Size = System::Drawing::Size(225, 26);
			this->dtpRegDeadline->TabIndex = 8;

			this->chkIsCurrent->AutoSize = true;
			this->chkIsCurrent->Location = System::Drawing::Point(745, 248);
			this->chkIsCurrent->Name = L"chkIsCurrent";
			this->chkIsCurrent->Text = L"Current Active Semester";
			this->chkIsCurrent->UseVisualStyleBackColor = true;
			this->chkIsCurrent->TabIndex = 9;

			// Action Buttons
			this->btnAdd->Location = System::Drawing::Point(600, 295);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(180, 34);
			this->btnAdd->TabIndex = 10;
			this->btnAdd->Text = L"Add Semester";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmSemesters::btnAdd_Click);

			this->btnUpdate->Location = System::Drawing::Point(790, 295);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(180, 34);
			this->btnUpdate->TabIndex = 11;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmSemesters::btnUpdate_Click);

			this->btnSetCurrent->Location = System::Drawing::Point(600, 340);
			this->btnSetCurrent->Name = L"btnSetCurrent";
			this->btnSetCurrent->Size = System::Drawing::Size(180, 34);
			this->btnSetCurrent->TabIndex = 12;
			this->btnSetCurrent->Text = L"Set as Current";
			this->btnSetCurrent->UseVisualStyleBackColor = true;
			this->btnSetCurrent->Click += gcnew System::EventHandler(this, &frmSemesters::btnSetCurrent_Click);

			this->btnClear->Location = System::Drawing::Point(790, 340);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(180, 34);
			this->btnClear->TabIndex = 13;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmSemesters::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(990, 510);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnSetCurrent);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->chkIsCurrent);
			this->Controls->Add(this->dtpRegDeadline);
			this->Controls->Add(this->lblRegDeadline);
			this->Controls->Add(this->dtpEndDate);
			this->Controls->Add(this->lblEndDate);
			this->Controls->Add(this->dtpStartDate);
			this->Controls->Add(this->lblStartDate);
			this->Controls->Add(this->cmbSemesterName);
			this->Controls->Add(this->lblSemesterName);
			this->Controls->Add(this->txtAcademicYear);
			this->Controls->Add(this->lblAcademicYear);
			this->Controls->Add(this->dgvSemesters);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Name = L"frmSemesters";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Manage Semesters";
			this->Load += gcnew System::EventHandler(this, &frmSemesters::frmSemesters_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSemesters))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadSemesters(String^ searchTerm) {
			String^ query =
				"SELECT semester_id, academic_year, semester_name, start_date, end_date, "
				"registration_deadline, is_current "
				"FROM semester "
				"WHERE (@search = '' OR academic_year LIKE @like OR semester_name LIKE @like) "
				"ORDER BY start_date DESC, semester_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvSemesters->DataSource = dt;
		}

		void ClearFields() {
			selectedSemesterId = 0;
			int year = DateTime::Now.Year;
			txtAcademicYear->Text = String::Format("{0}/{1}", year, year + 1);
			if (cmbSemesterName->Items->Count > 0) cmbSemesterName->SelectedIndex = 0;
			dtpStartDate->Value = DateTime::Now.Date;
			dtpEndDate->Value = DateTime::Now.Date.AddMonths(4);
			dtpRegDeadline->Value = DateTime::Now.Date.AddDays(21);
			chkIsCurrent->Checked = false;
		}

		bool ValidateInputs() {
			if (String::IsNullOrWhiteSpace(txtAcademicYear->Text) ||
				cmbSemesterName->SelectedIndex < 0 ||
				String::IsNullOrWhiteSpace(cmbSemesterName->Text)) {
				MessageBox::Show("Academic Year and Semester Name are required.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (dtpEndDate->Value.Date <= dtpStartDate->Value.Date) {
				MessageBox::Show("End Date must be after Start Date.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (dtpRegDeadline->Value.Date > dtpEndDate->Value.Date) {
				MessageBox::Show("Registration Deadline cannot be after the semester End Date.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		System::Void frmSemesters_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				ClearFields();
				LoadSemesters("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load semesters. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadSemesters(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search semesters. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadSemesters("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh semesters. Please try again.");
			}
		}

		System::Void dgvSemesters_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvSemesters->Rows[e->RowIndex];
			selectedSemesterId = Convert::ToInt32(row->Cells["semester_id"]->Value);
			txtAcademicYear->Text = row->Cells["academic_year"]->Value->ToString();
			cmbSemesterName->Text = row->Cells["semester_name"]->Value->ToString();
			if (row->Cells["start_date"]->Value != DBNull::Value) {
				dtpStartDate->Value = Convert::ToDateTime(row->Cells["start_date"]->Value);
			}
			if (row->Cells["end_date"]->Value != DBNull::Value) {
				dtpEndDate->Value = Convert::ToDateTime(row->Cells["end_date"]->Value);
			}
			if (row->Cells["registration_deadline"]->Value != DBNull::Value) {
				dtpRegDeadline->Value = Convert::ToDateTime(row->Cells["registration_deadline"]->Value);
			}
			if (row->Cells["is_current"]->Value != DBNull::Value) {
				chkIsCurrent->Checked = Convert::ToBoolean(row->Cells["is_current"]->Value);
			}
		}

		System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidateInputs()) return;

			try {
				if (chkIsCurrent->Checked) {
					MySqlCommand^ resetCmd = gcnew MySqlCommand("UPDATE semester SET is_current = FALSE");
					DatabaseManager::ExecuteNonQuery(resetCmd);
				}

				String^ sql =
					"INSERT INTO semester (academic_year, semester_name, start_date, end_date, "
					"registration_deadline, is_current) "
					"VALUES (@year, @name, @start, @end, @deadline, @current)";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@year", txtAcademicYear->Text->Trim());
				cmd->Parameters->AddWithValue("@name", cmbSemesterName->Text);
				cmd->Parameters->AddWithValue("@start", dtpStartDate->Value.Date);
				cmd->Parameters->AddWithValue("@end", dtpEndDate->Value.Date);
				cmd->Parameters->AddWithValue("@deadline", dtpRegDeadline->Value.Date);
				cmd->Parameters->AddWithValue("@current", chkIsCurrent->Checked);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Semester added.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadSemesters("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to add the semester right now. Please try again.");
			}
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedSemesterId == 0) {
				MessageBox::Show("Select a semester from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (!ValidateInputs()) return;

			try {
				if (chkIsCurrent->Checked) {
					MySqlCommand^ resetCmd = gcnew MySqlCommand("UPDATE semester SET is_current = FALSE");
					DatabaseManager::ExecuteNonQuery(resetCmd);
				}

				String^ sql =
					"UPDATE semester SET academic_year=@year, semester_name=@name, start_date=@start, "
					"end_date=@end, registration_deadline=@deadline, is_current=@current "
					"WHERE semester_id=@id";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@year", txtAcademicYear->Text->Trim());
				cmd->Parameters->AddWithValue("@name", cmbSemesterName->Text);
				cmd->Parameters->AddWithValue("@start", dtpStartDate->Value.Date);
				cmd->Parameters->AddWithValue("@end", dtpEndDate->Value.Date);
				cmd->Parameters->AddWithValue("@deadline", dtpRegDeadline->Value.Date);
				cmd->Parameters->AddWithValue("@current", chkIsCurrent->Checked);
				cmd->Parameters->AddWithValue("@id", selectedSemesterId);

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Semester updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadSemesters(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the semester right now. Please try again.");
			}
		}

		System::Void btnSetCurrent_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedSemesterId == 0) {
				MessageBox::Show("Select a semester from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			try {
				MySqlCommand^ resetCmd = gcnew MySqlCommand("UPDATE semester SET is_current = FALSE");
				DatabaseManager::ExecuteNonQuery(resetCmd);

				MySqlCommand^ setCmd = gcnew MySqlCommand(
					"UPDATE semester SET is_current = TRUE WHERE semester_id = @id");
				setCmd->Parameters->AddWithValue("@id", selectedSemesterId);
				DatabaseManager::ExecuteNonQuery(setCmd);

				MessageBox::Show("Current semester updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadSemesters(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to update the current semester right now. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
