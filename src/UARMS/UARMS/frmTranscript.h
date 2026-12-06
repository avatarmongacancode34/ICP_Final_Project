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

	public ref class frmTranscript : public System::Windows::Forms::Form
	{
	private:
		int loggedInStudentId;
		bool isLoading;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmTranscript(void)
		{
			InitializeComponent();
			loggedInStudentId = 0;
			isLoading = false;
		}

		frmTranscript(Person^ user)
		{
			InitializeComponent();
			isLoading = false;
			Student^ stu = dynamic_cast<Student^>(user);
			loggedInStudentId = (stu != nullptr) ? stu->StudentId : 0;
		}

	protected:
		~frmTranscript()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Label^ lblStudentInfo;
		System::Windows::Forms::Label^ lblSemester;
		System::Windows::Forms::ComboBox^ cmbSemester;
		System::Windows::Forms::Button^ btnRefresh;
		System::Windows::Forms::DataGridView^ dgvTranscript;
		System::Windows::Forms::Label^ lblSummary;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblStudentInfo = (gcnew System::Windows::Forms::Label());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->dgvTranscript = (gcnew System::Windows::Forms::DataGridView());
			this->lblSummary = (gcnew System::Windows::Forms::Label());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTranscript))->BeginInit();
			this->SuspendLayout();

			// Student Info Header
			this->lblStudentInfo->AutoSize = true;
			this->lblStudentInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblStudentInfo->Location = System::Drawing::Point(15, 14);
			this->lblStudentInfo->Name = L"lblStudentInfo";
			this->lblStudentInfo->Text = L"Academic Transcript";

			// Filter bar
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(15, 48);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Text = L"Semester:";

			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->Location = System::Drawing::Point(95, 45);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(260, 28);
			this->cmbSemester->TabIndex = 0;
			this->cmbSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmTranscript::cmbSemester_SelectedIndexChanged);

			this->btnRefresh->Location = System::Drawing::Point(370, 44);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 1;
			this->btnRefresh->Text = L"Refresh";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmTranscript::btnRefresh_Click);

			// Grid
			this->dgvTranscript->AllowUserToAddRows = false;
			this->dgvTranscript->AllowUserToDeleteRows = false;
			this->dgvTranscript->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvTranscript->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvTranscript->Location = System::Drawing::Point(15, 84);
			this->dgvTranscript->MultiSelect = false;
			this->dgvTranscript->Name = L"dgvTranscript";
			this->dgvTranscript->ReadOnly = true;
			this->dgvTranscript->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvTranscript->Size = System::Drawing::Size(910, 440);
			this->dgvTranscript->TabIndex = 2;

			// Summary
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblSummary->Location = System::Drawing::Point(15, 538);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->Text = L"Graded Credits: 0 | Filtered GPA: 0.00 | Official CGPA: 0.00";

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(940, 580);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->dgvTranscript);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->lblStudentInfo);
			this->Name = L"frmTranscript";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"My Grades / Transcript";
			this->Load += gcnew System::EventHandler(this, &frmTranscript::frmTranscript_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTranscript))->EndInit();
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

		double LoadStudentHeader() {
			if (loggedInStudentId <= 0) return 0.0;

			String^ query =
				"SELECT CONCAT(p.first_name, ' ', p.last_name) AS student_name, "
				"pr.program_name, s.academic_level, s.enrollment_status, s.cgpa "
				"FROM student s "
				"INNER JOIN person p ON s.person_id = p.person_id "
				"INNER JOIN program pr ON s.program_id = pr.program_id "
				"WHERE s.student_id = @sid";
			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@sid", loggedInStudentId);
			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);

			if (dt->Rows->Count == 1) {
				DataRow^ r = dt->Rows[0];
				double cgpa = (r["cgpa"] != DBNull::Value) ? Convert::ToDouble(r["cgpa"]) : 0.0;
				lblStudentInfo->Text = String::Format(
					"Student: {0} | Program: {1} | Level: {2} | Status: {3}",
					r["student_name"]->ToString(),
					r["program_name"]->ToString(),
					r["academic_level"]->ToString(),
					r["enrollment_status"]->ToString());
				return cgpa;
			}
			return 0.0;
		}

		void LoadTranscript() {
			if (loggedInStudentId <= 0) return;

			double officialCgpa = LoadStudentHeader();
			int semId = GetSelectedSemesterId();

			String^ query =
				"SELECT sem.academic_year, sem.semester_name, "
				"c.course_code, c.course_title, c.credit_hours, "
				"e.enrollment_status, "
				"g.continuous_assessment_score, g.exam_score, g.total_score, "
				"g.letter_grade, g.grade_point, g.date_recorded "
				"FROM enrollment e "
				"INNER JOIN course c ON e.course_id = c.course_id "
				"INNER JOIN semester sem ON e.semester_id = sem.semester_id "
				"LEFT JOIN grade g ON e.enrollment_id = g.enrollment_id "
				"WHERE e.student_id = @sid AND e.enrollment_status <> 'Dropped' "
				"AND (@semId = 0 OR e.semester_id = @semId) "
				"ORDER BY sem.start_date DESC, c.course_code ASC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@sid", loggedInStudentId);
			cmd->Parameters->AddWithValue("@semId", semId);

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvTranscript->DataSource = dt;

			int gradedCredits = 0;
			double weightedPoints = 0.0;
			for each (DataRow ^ r in dt->Rows) {
				if (r["grade_point"] != DBNull::Value) {
					int cr = Convert::ToInt32(r["credit_hours"]);
					double gp = Convert::ToDouble(r["grade_point"]);
					gradedCredits += cr;
					weightedPoints += (cr * gp);
				}
			}

			double filteredGpa = (gradedCredits > 0) ? (weightedPoints / gradedCredits) : 0.0;
			lblSummary->Text = String::Format(
				"Graded Credits (Shown): {0} | GPA (Shown): {1:F2} | Official CGPA: {2:F2}",
				gradedCredits, filteredGpa, officialCgpa);
		}

		System::Void frmTranscript_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadSemesters();
				LoadTranscript();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load transcript. Please try again.");
			}
		}

		System::Void cmbSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
			if (isLoading || this->DesignMode) return;
			try {
				LoadTranscript();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to filter transcript. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadSemesters();
				LoadTranscript();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh transcript. Please try again.");
			}
		}
	};
}
