#pragma once

#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "models/Faculty.h"
#include "utils/Utils.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmMyCourses : public System::Windows::Forms::Form
	{
	private:
		int loggedInFacultyId;
		bool isLoading;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmMyCourses(void)
		{
			InitializeComponent();
			loggedInFacultyId = 0;
			isLoading = false;
		}

		frmMyCourses(Person^ user)
		{
			InitializeComponent();
			isLoading = false;
			Faculty^ fac = dynamic_cast<Faculty^>(user);
			loggedInFacultyId = (fac != nullptr) ? fac->FacultyId : 0;
		}

	protected:
		~frmMyCourses()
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

		System::Windows::Forms::Label^ lblCoursesTitle;
		System::Windows::Forms::DataGridView^ dgvCourses;
		System::Windows::Forms::Label^ lblRosterTitle;
		System::Windows::Forms::DataGridView^ dgvRoster;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->lblCoursesTitle = (gcnew System::Windows::Forms::Label());
			this->dgvCourses = (gcnew System::Windows::Forms::DataGridView());
			this->lblRosterTitle = (gcnew System::Windows::Forms::Label());
			this->dgvRoster = (gcnew System::Windows::Forms::DataGridView());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCourses))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRoster))->BeginInit();
			this->SuspendLayout();

			// Filter bar
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(15, 18);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Text = L"Semester:";

			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->Location = System::Drawing::Point(95, 15);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(260, 28);
			this->cmbSemester->TabIndex = 0;
			this->cmbSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmMyCourses::cmbSemester_SelectedIndexChanged);

			this->btnRefresh->Location = System::Drawing::Point(370, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 1;
			this->btnRefresh->Text = L"Refresh";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmMyCourses::btnRefresh_Click);

			// Assigned Courses Grid
			this->lblCoursesTitle->AutoSize = true;
			this->lblCoursesTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			this->lblCoursesTitle->Location = System::Drawing::Point(15, 52);
			this->lblCoursesTitle->Name = L"lblCoursesTitle";
			this->lblCoursesTitle->Text = L"My Assigned Courses (click a course to view enrolled students):";

			this->dgvCourses->AllowUserToAddRows = false;
			this->dgvCourses->AllowUserToDeleteRows = false;
			this->dgvCourses->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvCourses->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvCourses->Location = System::Drawing::Point(15, 78);
			this->dgvCourses->MultiSelect = false;
			this->dgvCourses->Name = L"dgvCourses";
			this->dgvCourses->ReadOnly = true;
			this->dgvCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvCourses->Size = System::Drawing::Size(910, 220);
			this->dgvCourses->TabIndex = 2;
			this->dgvCourses->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmMyCourses::dgvCourses_CellClick);

			// Course Roster Grid
			this->lblRosterTitle->AutoSize = true;
			this->lblRosterTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			this->lblRosterTitle->Location = System::Drawing::Point(15, 312);
			this->lblRosterTitle->Name = L"lblRosterTitle";
			this->lblRosterTitle->Text = L"Enrolled Students Roster:";

			this->dgvRoster->AllowUserToAddRows = false;
			this->dgvRoster->AllowUserToDeleteRows = false;
			this->dgvRoster->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvRoster->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvRoster->Location = System::Drawing::Point(15, 338);
			this->dgvRoster->MultiSelect = false;
			this->dgvRoster->Name = L"dgvRoster";
			this->dgvRoster->ReadOnly = true;
			this->dgvRoster->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvRoster->Size = System::Drawing::Size(910, 235);
			this->dgvRoster->TabIndex = 3;

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(940, 590);
			this->Controls->Add(this->dgvRoster);
			this->Controls->Add(this->lblRosterTitle);
			this->Controls->Add(this->dgvCourses);
			this->Controls->Add(this->lblCoursesTitle);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->lblSemester);
			this->Name = L"frmMyCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"My Assigned Courses";
			this->Load += gcnew System::EventHandler(this, &frmMyCourses::frmMyCourses_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCourses))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRoster))->EndInit();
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

		void LoadAssignedCourses() {
			if (loggedInFacultyId <= 0) return;

			int semId = GetSelectedSemesterId();
			String^ query =
				"SELECT fc.course_id, fc.semester_id, "
				"sem.academic_year, sem.semester_name, "
				"c.course_code, c.course_title, c.credit_hours, c.academic_level, "
				"d.department_name, "
				"(SELECT COUNT(*) FROM enrollment e "
				" WHERE e.course_id = fc.course_id AND e.semester_id = fc.semester_id "
				" AND e.enrollment_status <> 'Dropped') AS enrolled_students "
				"FROM faculty_course fc "
				"INNER JOIN course c ON fc.course_id = c.course_id "
				"INNER JOIN department d ON c.department_id = d.department_id "
				"INNER JOIN semester sem ON fc.semester_id = sem.semester_id "
				"WHERE fc.faculty_id = @fid AND (@semId = 0 OR fc.semester_id = @semId) "
				"ORDER BY sem.start_date DESC, c.course_code ASC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@fid", loggedInFacultyId);
			cmd->Parameters->AddWithValue("@semId", semId);

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvCourses->DataSource = dt;
			dgvRoster->DataSource = nullptr;
			lblRosterTitle->Text = "Enrolled Students Roster:";

			if (dgvCourses->Columns->Contains("course_id")) {
				dgvCourses->Columns["course_id"]->Visible = false;
			}
			if (dgvCourses->Columns->Contains("semester_id")) {
				dgvCourses->Columns["semester_id"]->Visible = false;
			}
		}

		void LoadRoster(int courseId, int semesterId, String^ courseLabel) {
			String^ query =
				"SELECT e.enrollment_id, s.student_id, "
				"CONCAT(p.first_name, ' ', p.last_name) AS student_name, "
				"p.email, s.academic_level, e.enrollment_date, e.enrollment_status "
				"FROM enrollment e "
				"INNER JOIN faculty_course fc ON fc.course_id = e.course_id "
				" AND fc.semester_id = e.semester_id AND fc.faculty_id = @fid "
				"INNER JOIN student s ON e.student_id = s.student_id "
				"INNER JOIN person p ON s.person_id = p.person_id "
				"WHERE e.course_id = @cid AND e.semester_id = @sid "
				"AND e.enrollment_status <> 'Dropped' "
				"ORDER BY p.last_name, p.first_name";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@fid", loggedInFacultyId);
			cmd->Parameters->AddWithValue("@cid", courseId);
			cmd->Parameters->AddWithValue("@sid", semesterId);

			dgvRoster->DataSource = DatabaseManager::ExecuteQuery(cmd);
			lblRosterTitle->Text = "Enrolled Students Roster - " + courseLabel + ":";
		}

		System::Void frmMyCourses_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadSemesters();
				LoadAssignedCourses();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load assigned courses. Please try again.");
			}
		}

		System::Void cmbSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
			if (isLoading || this->DesignMode) return;
			try {
				LoadAssignedCourses();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to filter assigned courses. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadSemesters();
				LoadAssignedCourses();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh assigned courses. Please try again.");
			}
		}

		System::Void dgvCourses_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			try {
				DataGridViewRow^ row = dgvCourses->Rows[e->RowIndex];
				int courseId = Convert::ToInt32(row->Cells["course_id"]->Value);
				int semesterId = Convert::ToInt32(row->Cells["semester_id"]->Value);
				String^ label = row->Cells["course_code"]->Value->ToString() + " - " +
					row->Cells["course_title"]->Value->ToString();
				LoadRoster(courseId, semesterId, label);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load the course roster. Please try again.");
			}
		}
	};
}
