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

	public ref class frmRegisterCourses : public System::Windows::Forms::Form
	{
	private:
		int loggedInStudentId;
		int currentSemesterId;
		DateTime currentRegDeadline;
		bool hasCurrentSemester;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmRegisterCourses(void)
		{
			InitializeComponent();
			loggedInStudentId = 0;
			currentSemesterId = 0;
			currentRegDeadline = DateTime::MinValue;
			hasCurrentSemester = false;
		}

		frmRegisterCourses(Person^ user)
		{
			InitializeComponent();
			currentSemesterId = 0;
			currentRegDeadline = DateTime::MinValue;
			hasCurrentSemester = false;
			Student^ stu = dynamic_cast<Student^>(user);
			loggedInStudentId = (stu != nullptr) ? stu->StudentId : 0;
		}

	protected:
		~frmRegisterCourses()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Label^ lblSemesterInfo;
		System::Windows::Forms::Label^ lblSearch;
		System::Windows::Forms::TextBox^ txtSearch;
		System::Windows::Forms::Button^ btnSearch;
		System::Windows::Forms::Button^ btnRefresh;

		System::Windows::Forms::Label^ lblAvailable;
		System::Windows::Forms::DataGridView^ dgvAvailable;

		System::Windows::Forms::Button^ btnRegister;
		System::Windows::Forms::Button^ btnDrop;

		System::Windows::Forms::Label^ lblEnrolled;
		System::Windows::Forms::DataGridView^ dgvEnrolled;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblSemesterInfo = (gcnew System::Windows::Forms::Label());
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->lblAvailable = (gcnew System::Windows::Forms::Label());
			this->dgvAvailable = (gcnew System::Windows::Forms::DataGridView());
			this->btnRegister = (gcnew System::Windows::Forms::Button());
			this->btnDrop = (gcnew System::Windows::Forms::Button());
			this->lblEnrolled = (gcnew System::Windows::Forms::Label());
			this->dgvEnrolled = (gcnew System::Windows::Forms::DataGridView());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAvailable))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEnrolled))->BeginInit();
			this->SuspendLayout();

			// Semester Banner
			this->lblSemesterInfo->AutoSize = true;
			this->lblSemesterInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblSemesterInfo->Location = System::Drawing::Point(15, 14);
			this->lblSemesterInfo->Name = L"lblSemesterInfo";
			this->lblSemesterInfo->Text = L"Current Semester: Loading...";

			// Search bar
			this->lblSearch->AutoSize = true;
			this->lblSearch->Location = System::Drawing::Point(15, 48);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Text = L"Search Courses:";

			this->txtSearch->Location = System::Drawing::Point(130, 45);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(260, 26);
			this->txtSearch->TabIndex = 0;

			this->btnSearch->Location = System::Drawing::Point(400, 44);
			this->btnSearch->Name = L"btnSearch";
			this->btnSearch->Size = System::Drawing::Size(90, 28);
			this->btnSearch->TabIndex = 1;
			this->btnSearch->Text = L"Search";
			this->btnSearch->UseVisualStyleBackColor = true;
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmRegisterCourses::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(500, 44);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 2;
			this->btnRefresh->Text = L"Refresh";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmRegisterCourses::btnRefresh_Click);

			// Available Courses Grid
			this->lblAvailable->AutoSize = true;
			this->lblAvailable->Location = System::Drawing::Point(15, 82);
			this->lblAvailable->Name = L"lblAvailable";
			this->lblAvailable->Text = L"Available Active Courses:";

			this->dgvAvailable->AllowUserToAddRows = false;
			this->dgvAvailable->AllowUserToDeleteRows = false;
			this->dgvAvailable->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvAvailable->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAvailable->Location = System::Drawing::Point(15, 105);
			this->dgvAvailable->MultiSelect = false;
			this->dgvAvailable->Name = L"dgvAvailable";
			this->dgvAvailable->ReadOnly = true;
			this->dgvAvailable->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAvailable->Size = System::Drawing::Size(910, 195);
			this->dgvAvailable->TabIndex = 3;

			// Action Buttons
			this->btnRegister->Location = System::Drawing::Point(15, 312);
			this->btnRegister->Name = L"btnRegister";
			this->btnRegister->Size = System::Drawing::Size(200, 34);
			this->btnRegister->TabIndex = 4;
			this->btnRegister->Text = L"Register Selected Course";
			this->btnRegister->UseVisualStyleBackColor = true;
			this->btnRegister->Click += gcnew System::EventHandler(this, &frmRegisterCourses::btnRegister_Click);

			this->btnDrop->Location = System::Drawing::Point(230, 312);
			this->btnDrop->Name = L"btnDrop";
			this->btnDrop->Size = System::Drawing::Size(200, 34);
			this->btnDrop->TabIndex = 5;
			this->btnDrop->Text = L"Drop Selected Enrollment";
			this->btnDrop->UseVisualStyleBackColor = true;
			this->btnDrop->Click += gcnew System::EventHandler(this, &frmRegisterCourses::btnDrop_Click);

			// Enrolled Courses Grid
			this->lblEnrolled->AutoSize = true;
			this->lblEnrolled->Location = System::Drawing::Point(15, 358);
			this->lblEnrolled->Name = L"lblEnrolled";
			this->lblEnrolled->Text = L"My Registered Courses (Current Semester):";

			this->dgvEnrolled->AllowUserToAddRows = false;
			this->dgvEnrolled->AllowUserToDeleteRows = false;
			this->dgvEnrolled->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvEnrolled->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvEnrolled->Location = System::Drawing::Point(15, 381);
			this->dgvEnrolled->MultiSelect = false;
			this->dgvEnrolled->Name = L"dgvEnrolled";
			this->dgvEnrolled->ReadOnly = true;
			this->dgvEnrolled->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvEnrolled->Size = System::Drawing::Size(910, 200);
			this->dgvEnrolled->TabIndex = 6;

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(940, 600);
			this->Controls->Add(this->dgvEnrolled);
			this->Controls->Add(this->lblEnrolled);
			this->Controls->Add(this->btnDrop);
			this->Controls->Add(this->btnRegister);
			this->Controls->Add(this->dgvAvailable);
			this->Controls->Add(this->lblAvailable);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->lblSemesterInfo);
			this->Name = L"frmRegisterCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Course Registration";
			this->Load += gcnew System::EventHandler(this, &frmRegisterCourses::frmRegisterCourses_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAvailable))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEnrolled))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadCurrentSemester() {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT semester_id, academic_year, semester_name, registration_deadline "
				"FROM semester WHERE is_current = TRUE ORDER BY semester_id DESC LIMIT 1");
			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);

			if (dt->Rows->Count == 1) {
				DataRow^ r = dt->Rows[0];
				hasCurrentSemester = true;
				currentSemesterId = Convert::ToInt32(r["semester_id"]);
				currentRegDeadline = Convert::ToDateTime(r["registration_deadline"]);
				bool isOpen = DateTime::Now.Date <= currentRegDeadline.Date;

				lblSemesterInfo->Text = String::Format(
					"Current Semester: {0} {1} | Registration Deadline: {2:yyyy-MM-dd} ({3})",
					r["academic_year"]->ToString(),
					r["semester_name"]->ToString(),
					currentRegDeadline,
					isOpen ? "Open" : "Closed");
			}
			else {
				hasCurrentSemester = false;
				currentSemesterId = 0;
				lblSemesterInfo->Text = "Current Semester: None active (contact Administrator).";
			}
		}

		void LoadAvailableCourses(String^ searchTerm) {
			if (!hasCurrentSemester || loggedInStudentId <= 0) {
				dgvAvailable->DataSource = nullptr;
				return;
			}

			String^ query =
				"SELECT c.course_id, c.course_code, c.course_title, c.credit_hours, "
				"c.academic_level, d.department_name, c.description "
				"FROM course c "
				"INNER JOIN department d ON c.department_id = d.department_id "
				"WHERE c.is_active = TRUE "
				"AND c.course_id NOT IN ("
				"  SELECT e.course_id FROM enrollment e "
				"  WHERE e.student_id = @sid AND e.semester_id = @semId AND e.enrollment_status <> 'Dropped'"
				") "
				"AND (@search = '' OR c.course_code LIKE @like OR c.course_title LIKE @like "
				"OR d.department_name LIKE @like OR COALESCE(c.academic_level, '') LIKE @like) "
				"ORDER BY c.course_code ASC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@sid", loggedInStudentId);
			cmd->Parameters->AddWithValue("@semId", currentSemesterId);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			dgvAvailable->DataSource = DatabaseManager::ExecuteQuery(cmd);
		}

		void LoadMyEnrollments() {
			if (!hasCurrentSemester || loggedInStudentId <= 0) {
				dgvEnrolled->DataSource = nullptr;
				return;
			}

			String^ query =
				"SELECT e.enrollment_id, c.course_id, c.course_code, c.course_title, "
				"c.credit_hours, e.enrollment_date, e.enrollment_status "
				"FROM enrollment e "
				"INNER JOIN course c ON e.course_id = c.course_id "
				"WHERE e.student_id = @sid AND e.semester_id = @semId "
				"ORDER BY e.enrollment_id DESC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@sid", loggedInStudentId);
			cmd->Parameters->AddWithValue("@semId", currentSemesterId);

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvEnrolled->DataSource = dt;

			if (dgvEnrolled->Columns->Contains("course_id")) {
				dgvEnrolled->Columns["course_id"]->Visible = false;
			}
		}

		System::Void frmRegisterCourses_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadCurrentSemester();
				LoadAvailableCourses("");
				LoadMyEnrollments();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load course registration details. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadAvailableCourses(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search courses. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadCurrentSemester();
				LoadAvailableCourses("");
				LoadMyEnrollments();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh courses. Please try again.");
			}
		}

		System::Void btnRegister_Click(System::Object^ sender, System::EventArgs^ e) {
			if (loggedInStudentId <= 0) {
				MessageBox::Show("Only logged-in Students can register for courses.", "Access Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				return;
			}
			if (!hasCurrentSemester) {
				MessageBox::Show("There is no active semester open for registration.", "Registration Closed",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (DateTime::Now.Date > currentRegDeadline.Date) {
				MessageBox::Show("Course registration closed on " + currentRegDeadline.ToString("yyyy-MM-dd") + ".",
					"Registration Closed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (dgvAvailable->SelectedRows->Count == 0) {
				MessageBox::Show("Select a course from Available Active Courses first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			int courseId = Convert::ToInt32(dgvAvailable->SelectedRows[0]->Cells["course_id"]->Value);

			try {
				String^ sql =
					"INSERT INTO enrollment (student_id, course_id, semester_id, enrollment_date, enrollment_status) "
					"VALUES (@sid, @cid, @semId, @today, 'Enrolled') "
					"ON DUPLICATE KEY UPDATE enrollment_status = 'Enrolled', enrollment_date = @today";

				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@sid", loggedInStudentId);
				cmd->Parameters->AddWithValue("@cid", courseId);
				cmd->Parameters->AddWithValue("@semId", currentSemesterId);
				cmd->Parameters->AddWithValue("@today", DateTime::Now.Date);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Course registered successfully.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadAvailableCourses(txtSearch->Text->Trim());
				LoadMyEnrollments();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to register for the course right now. Please try again.",
					"You are already registered for this course in the current semester.", nullptr);
			}
		}

		System::Void btnDrop_Click(System::Object^ sender, System::EventArgs^ e) {
			if (loggedInStudentId <= 0 || !hasCurrentSemester) return;

			if (dgvEnrolled->SelectedRows->Count == 0) {
				MessageBox::Show("Select an enrollment from My Registered Courses first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			DataGridViewRow^ row = dgvEnrolled->SelectedRows[0];
			int enrollmentId = Convert::ToInt32(row->Cells["enrollment_id"]->Value);
			String^ status = row->Cells["enrollment_status"]->Value->ToString();

			if (status == "Dropped") {
				MessageBox::Show("This course is already dropped.", "Already Dropped",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}

			try {
				// Prevent dropping a course that already has a recorded grade
				MySqlCommand^ gradeCheck = gcnew MySqlCommand(
					"SELECT COUNT(*) AS cnt FROM grade WHERE enrollment_id = @eid");
				gradeCheck->Parameters->AddWithValue("@eid", enrollmentId);
				DataTable^ chkDt = DatabaseManager::ExecuteQuery(gradeCheck);
				if (Convert::ToInt32(chkDt->Rows[0]["cnt"]) > 0) {
					MessageBox::Show("Cannot drop this course because a grade has already been recorded.",
						"Drop Not Allowed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}

				if (MessageBox::Show("Drop the selected course for this semester?", "Confirm Drop",
					MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
					return;
				}

				MySqlCommand^ dropCmd = gcnew MySqlCommand(
					"UPDATE enrollment SET enrollment_status = 'Dropped' "
					"WHERE enrollment_id = @eid AND student_id = @sid");
				dropCmd->Parameters->AddWithValue("@eid", enrollmentId);
				dropCmd->Parameters->AddWithValue("@sid", loggedInStudentId);
				DatabaseManager::ExecuteNonQuery(dropCmd);

				MessageBox::Show("Course dropped.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadAvailableCourses(txtSearch->Text->Trim());
				LoadMyEnrollments();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to drop the course right now. Please try again.");
			}
		}
	};
}
