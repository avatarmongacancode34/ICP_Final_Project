#pragma once

#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "models/Faculty.h"
#include "models/Grade.h"
#include "utils/Utils.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmEnterGrades : public System::Windows::Forms::Form
	{
	private:
		int loggedInFacultyId;
		int selectedEnrollmentId;
		int selectedStudentId;
		bool isLoading;
		DataTable^ assignedCoursesDt;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmEnterGrades(void)
		{
			InitializeComponent();
			loggedInFacultyId = 0;
			selectedEnrollmentId = 0;
			selectedStudentId = 0;
			isLoading = false;
			assignedCoursesDt = nullptr;
		}

		frmEnterGrades(Person^ user)
		{
			InitializeComponent();
			selectedEnrollmentId = 0;
			selectedStudentId = 0;
			isLoading = false;
			assignedCoursesDt = nullptr;
			Faculty^ fac = dynamic_cast<Faculty^>(user);
			loggedInFacultyId = (fac != nullptr) ? fac->FacultyId : 0;
		}

	protected:
		~frmEnterGrades()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Label^ lblAssignedCourse;
		System::Windows::Forms::ComboBox^ cmbAssignedCourse;
		System::Windows::Forms::Button^ btnRefresh;

		System::Windows::Forms::DataGridView^ dgvEnrollments;

		System::Windows::Forms::Label^ lblStudent;
		System::Windows::Forms::TextBox^ txtStudent;
		System::Windows::Forms::Label^ lblCaScore;
		System::Windows::Forms::NumericUpDown^ numCaScore;
		System::Windows::Forms::Label^ lblExamScore;
		System::Windows::Forms::NumericUpDown^ numExamScore;
		System::Windows::Forms::Label^ lblTotalScore;
		System::Windows::Forms::TextBox^ txtTotalScore;
		System::Windows::Forms::Label^ lblLetterGrade;
		System::Windows::Forms::TextBox^ txtLetterGrade;
		System::Windows::Forms::Label^ lblGradePoint;
		System::Windows::Forms::TextBox^ txtGradePoint;

		System::Windows::Forms::Button^ btnSaveGrade;
		System::Windows::Forms::Button^ btnClear;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblAssignedCourse = (gcnew System::Windows::Forms::Label());
			this->cmbAssignedCourse = (gcnew System::Windows::Forms::ComboBox());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->dgvEnrollments = (gcnew System::Windows::Forms::DataGridView());

			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->txtStudent = (gcnew System::Windows::Forms::TextBox());
			this->lblCaScore = (gcnew System::Windows::Forms::Label());
			this->numCaScore = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblExamScore = (gcnew System::Windows::Forms::Label());
			this->numExamScore = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblTotalScore = (gcnew System::Windows::Forms::Label());
			this->txtTotalScore = (gcnew System::Windows::Forms::TextBox());
			this->lblLetterGrade = (gcnew System::Windows::Forms::Label());
			this->txtLetterGrade = (gcnew System::Windows::Forms::TextBox());
			this->lblGradePoint = (gcnew System::Windows::Forms::Label());
			this->txtGradePoint = (gcnew System::Windows::Forms::TextBox());

			this->btnSaveGrade = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEnrollments))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCaScore))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numExamScore))->BeginInit();
			this->SuspendLayout();

			// Top bar
			this->lblAssignedCourse->AutoSize = true;
			this->lblAssignedCourse->Location = System::Drawing::Point(15, 18);
			this->lblAssignedCourse->Name = L"lblAssignedCourse";
			this->lblAssignedCourse->Text = L"Assigned Course:";

			this->cmbAssignedCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAssignedCourse->Location = System::Drawing::Point(140, 15);
			this->cmbAssignedCourse->Name = L"cmbAssignedCourse";
			this->cmbAssignedCourse->Size = System::Drawing::Size(440, 28);
			this->cmbAssignedCourse->TabIndex = 0;
			this->cmbAssignedCourse->SelectedIndexChanged += gcnew System::EventHandler(this, &frmEnterGrades::cmbAssignedCourse_SelectedIndexChanged);

			this->btnRefresh->Location = System::Drawing::Point(595, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(95, 28);
			this->btnRefresh->TabIndex = 1;
			this->btnRefresh->Text = L"Refresh";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmEnterGrades::btnRefresh_Click);

			// Enrollments Grid
			this->dgvEnrollments->AllowUserToAddRows = false;
			this->dgvEnrollments->AllowUserToDeleteRows = false;
			this->dgvEnrollments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvEnrollments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvEnrollments->Location = System::Drawing::Point(15, 55);
			this->dgvEnrollments->MultiSelect = false;
			this->dgvEnrollments->Name = L"dgvEnrollments";
			this->dgvEnrollments->ReadOnly = true;
			this->dgvEnrollments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvEnrollments->Size = System::Drawing::Size(610, 450);
			this->dgvEnrollments->TabIndex = 2;
			this->dgvEnrollments->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmEnterGrades::dgvEnrollments_CellClick);

			// Grade Entry Inputs
			this->lblStudent->AutoSize = true;
			this->lblStudent->Location = System::Drawing::Point(640, 62);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Text = L"Student:";

			this->txtStudent->Location = System::Drawing::Point(760, 59);
			this->txtStudent->Name = L"txtStudent";
			this->txtStudent->ReadOnly = true;
			this->txtStudent->Size = System::Drawing::Size(235, 26);
			this->txtStudent->TabIndex = 3;

			this->lblCaScore->AutoSize = true;
			this->lblCaScore->Location = System::Drawing::Point(640, 102);
			this->lblCaScore->Name = L"lblCaScore";
			this->lblCaScore->Text = L"CA Score:";

			this->numCaScore->DecimalPlaces = 2;
			this->numCaScore->Location = System::Drawing::Point(760, 99);
			this->numCaScore->Maximum = System::Decimal(100);
			this->numCaScore->Minimum = System::Decimal(0);
			this->numCaScore->Name = L"numCaScore";
			this->numCaScore->Size = System::Drawing::Size(235, 26);
			this->numCaScore->TabIndex = 4;
			this->numCaScore->ValueChanged += gcnew System::EventHandler(this, &frmEnterGrades::Score_ValueChanged);

			this->lblExamScore->AutoSize = true;
			this->lblExamScore->Location = System::Drawing::Point(640, 142);
			this->lblExamScore->Name = L"lblExamScore";
			this->lblExamScore->Text = L"Exam Score:";

			this->numExamScore->DecimalPlaces = 2;
			this->numExamScore->Location = System::Drawing::Point(760, 139);
			this->numExamScore->Maximum = System::Decimal(100);
			this->numExamScore->Minimum = System::Decimal(0);
			this->numExamScore->Name = L"numExamScore";
			this->numExamScore->Size = System::Drawing::Size(235, 26);
			this->numExamScore->TabIndex = 5;
			this->numExamScore->ValueChanged += gcnew System::EventHandler(this, &frmEnterGrades::Score_ValueChanged);

			this->lblTotalScore->AutoSize = true;
			this->lblTotalScore->Location = System::Drawing::Point(640, 182);
			this->lblTotalScore->Name = L"lblTotalScore";
			this->lblTotalScore->Text = L"Total Score:";

			this->txtTotalScore->Location = System::Drawing::Point(760, 179);
			this->txtTotalScore->Name = L"txtTotalScore";
			this->txtTotalScore->ReadOnly = true;
			this->txtTotalScore->Size = System::Drawing::Size(235, 26);
			this->txtTotalScore->TabIndex = 6;

			this->lblLetterGrade->AutoSize = true;
			this->lblLetterGrade->Location = System::Drawing::Point(640, 222);
			this->lblLetterGrade->Name = L"lblLetterGrade";
			this->lblLetterGrade->Text = L"Letter Grade:";

			this->txtLetterGrade->Location = System::Drawing::Point(760, 219);
			this->txtLetterGrade->Name = L"txtLetterGrade";
			this->txtLetterGrade->ReadOnly = true;
			this->txtLetterGrade->Size = System::Drawing::Size(235, 26);
			this->txtLetterGrade->TabIndex = 7;

			this->lblGradePoint->AutoSize = true;
			this->lblGradePoint->Location = System::Drawing::Point(640, 262);
			this->lblGradePoint->Name = L"lblGradePoint";
			this->lblGradePoint->Text = L"Grade Point:";

			this->txtGradePoint->Location = System::Drawing::Point(760, 259);
			this->txtGradePoint->Name = L"txtGradePoint";
			this->txtGradePoint->ReadOnly = true;
			this->txtGradePoint->Size = System::Drawing::Size(235, 26);
			this->txtGradePoint->TabIndex = 8;

			// Action Buttons
			this->btnSaveGrade->Location = System::Drawing::Point(640, 315);
			this->btnSaveGrade->Name = L"btnSaveGrade";
			this->btnSaveGrade->Size = System::Drawing::Size(172, 36);
			this->btnSaveGrade->TabIndex = 9;
			this->btnSaveGrade->Text = L"Save Grade";
			this->btnSaveGrade->UseVisualStyleBackColor = true;
			this->btnSaveGrade->Click += gcnew System::EventHandler(this, &frmEnterGrades::btnSaveGrade_Click);

			this->btnClear->Location = System::Drawing::Point(823, 315);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(172, 36);
			this->btnClear->TabIndex = 10;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmEnterGrades::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1015, 525);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnSaveGrade);
			this->Controls->Add(this->txtGradePoint);
			this->Controls->Add(this->lblGradePoint);
			this->Controls->Add(this->txtLetterGrade);
			this->Controls->Add(this->lblLetterGrade);
			this->Controls->Add(this->txtTotalScore);
			this->Controls->Add(this->lblTotalScore);
			this->Controls->Add(this->numExamScore);
			this->Controls->Add(this->lblExamScore);
			this->Controls->Add(this->numCaScore);
			this->Controls->Add(this->lblCaScore);
			this->Controls->Add(this->txtStudent);
			this->Controls->Add(this->lblStudent);
			this->Controls->Add(this->dgvEnrollments);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->cmbAssignedCourse);
			this->Controls->Add(this->lblAssignedCourse);
			this->Name = L"frmEnterGrades";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Enter Student Grades";
			this->Load += gcnew System::EventHandler(this, &frmEnterGrades::frmEnterGrades_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEnrollments))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCaScore))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numExamScore))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void UpdateGradePreview() {
			Grade^ g = gcnew Grade();
			g->ContinuousAssessmentScore = Convert::ToDouble(numCaScore->Value);
			g->ExamScore = Convert::ToDouble(numExamScore->Value);
			double total = g->calculateTotal();
			g->computeLetterGrade();

			txtTotalScore->Text = total.ToString("F2");
			txtLetterGrade->Text = g->LetterGrade;
			txtGradePoint->Text = g->GradePoint.ToString("F2");
		}

		void LoadAssignedCourses() {
			isLoading = true;
			try {
				if (loggedInFacultyId <= 0) {
					assignedCoursesDt = nullptr;
					cmbAssignedCourse->DataSource = nullptr;
					return;
				}

				String^ query =
					"SELECT fc.course_id, fc.semester_id, "
					"CONCAT(c.course_code, ' - ', c.course_title, ' (', sem.academic_year, ' ', sem.semester_name, ')') AS label "
					"FROM faculty_course fc "
					"INNER JOIN course c ON fc.course_id = c.course_id "
					"INNER JOIN semester sem ON fc.semester_id = sem.semester_id "
					"WHERE fc.faculty_id = @fid "
					"ORDER BY sem.is_current DESC, sem.start_date DESC, c.course_code ASC";

				MySqlCommand^ cmd = gcnew MySqlCommand(query);
				cmd->Parameters->AddWithValue("@fid", loggedInFacultyId);

				assignedCoursesDt = DatabaseManager::ExecuteQuery(cmd);
				cmbAssignedCourse->DataSource = assignedCoursesDt;
				cmbAssignedCourse->DisplayMember = "label";
			}
			finally {
				isLoading = false;
			}
		}

		void LoadEnrollmentsForSelectedCourse() {
			ClearFields();
			if (assignedCoursesDt == nullptr || cmbAssignedCourse->SelectedIndex < 0 ||
				cmbAssignedCourse->SelectedIndex >= assignedCoursesDt->Rows->Count) {
				dgvEnrollments->DataSource = nullptr;
				return;
			}

			DataRow^ courseRow = assignedCoursesDt->Rows[cmbAssignedCourse->SelectedIndex];
			int courseId = Convert::ToInt32(courseRow["course_id"]);
			int semesterId = Convert::ToInt32(courseRow["semester_id"]);

			String^ query =
				"SELECT e.enrollment_id, e.student_id, "
				"CONCAT(p.first_name, ' ', p.last_name) AS student_name, p.email, "
				"e.enrollment_status, "
				"g.continuous_assessment_score, g.exam_score, g.total_score, "
				"g.letter_grade, g.grade_point, g.date_recorded "
				"FROM enrollment e "
				"INNER JOIN faculty_course fc ON fc.course_id = e.course_id "
				" AND fc.semester_id = e.semester_id AND fc.faculty_id = @fid "
				"INNER JOIN student s ON e.student_id = s.student_id "
				"INNER JOIN person p ON s.person_id = p.person_id "
				"LEFT JOIN grade g ON e.enrollment_id = g.enrollment_id "
				"WHERE e.course_id = @cid AND e.semester_id = @sid "
				"AND e.enrollment_status <> 'Dropped' "
				"ORDER BY p.last_name, p.first_name";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@fid", loggedInFacultyId);
			cmd->Parameters->AddWithValue("@cid", courseId);
			cmd->Parameters->AddWithValue("@sid", semesterId);

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvEnrollments->DataSource = dt;

			if (dgvEnrollments->Columns->Contains("student_id")) {
				dgvEnrollments->Columns["student_id"]->Visible = false;
			}
		}

		void ClearFields() {
			selectedEnrollmentId = 0;
			selectedStudentId = 0;
			txtStudent->Clear();
			numCaScore->Value = System::Decimal(0);
			numExamScore->Value = System::Decimal(0);
			UpdateGradePreview();
		}

		void RecalculateStudentCgpa(int studentId) {
			String^ cgpaSql =
				"UPDATE student "
				"SET cgpa = COALESCE(("
				"  SELECT ROUND(SUM(g.grade_point * c.credit_hours) / NULLIF(SUM(c.credit_hours), 0), 2) "
				"  FROM enrollment e "
				"  INNER JOIN grade g ON e.enrollment_id = g.enrollment_id "
				"  INNER JOIN course c ON e.course_id = c.course_id "
				"  WHERE e.student_id = @sid AND e.enrollment_status <> 'Dropped'"
				"), 0.00) "
				"WHERE student_id = @sid";
			MySqlCommand^ cmd = gcnew MySqlCommand(cgpaSql);
			cmd->Parameters->AddWithValue("@sid", studentId);
			DatabaseManager::ExecuteNonQuery(cmd);
		}

		System::Void frmEnterGrades_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadAssignedCourses();
				LoadEnrollmentsForSelectedCourse();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load assigned courses. Please try again.");
			}
		}

		System::Void cmbAssignedCourse_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
			if (isLoading || this->DesignMode) return;
			try {
				LoadEnrollmentsForSelectedCourse();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load enrolled students. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadAssignedCourses();
				LoadEnrollmentsForSelectedCourse();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh grades. Please try again.");
			}
		}

		System::Void Score_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
			UpdateGradePreview();
		}

		System::Void dgvEnrollments_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvEnrollments->Rows[e->RowIndex];
			selectedEnrollmentId = Convert::ToInt32(row->Cells["enrollment_id"]->Value);
			selectedStudentId = Convert::ToInt32(row->Cells["student_id"]->Value);
			txtStudent->Text = row->Cells["student_name"]->Value->ToString();

			Decimal ca = (row->Cells["continuous_assessment_score"]->Value != DBNull::Value)
				? Convert::ToDecimal(row->Cells["continuous_assessment_score"]->Value) : System::Decimal(0);
			Decimal exam = (row->Cells["exam_score"]->Value != DBNull::Value)
				? Convert::ToDecimal(row->Cells["exam_score"]->Value) : System::Decimal(0);

			if (ca >= numCaScore->Minimum && ca <= numCaScore->Maximum) numCaScore->Value = ca;
			if (exam >= numExamScore->Minimum && exam <= numExamScore->Maximum) numExamScore->Value = exam;
			UpdateGradePreview();
		}

		System::Void btnSaveGrade_Click(System::Object^ sender, System::EventArgs^ e) {
			if (loggedInFacultyId <= 0) {
				MessageBox::Show("Only logged-in Faculty members can enter grades.", "Access Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				return;
			}
			if (cmbAssignedCourse->SelectedIndex < 0) {
				MessageBox::Show("Select an assigned course first.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			if (selectedEnrollmentId == 0) {
				MessageBox::Show("Select a student from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			double caScore = Convert::ToDouble(numCaScore->Value);
			double examScore = Convert::ToDouble(numExamScore->Value);
			if (!Utils::IsScoreInRange(caScore, 0.0, 100.0) ||
				!Utils::IsScoreInRange(examScore, 0.0, 100.0)) {
				MessageBox::Show("CA score and Exam score must each be between 0.00 and 100.00.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			Grade^ g = gcnew Grade();
			g->ContinuousAssessmentScore = caScore;
			g->ExamScore = examScore;
			double total = g->calculateTotal();

			if (!Utils::IsScoreInRange(total, 0.0, 100.0)) {
				MessageBox::Show("Total score (CA + Exam) must be between 0.00 and 100.00.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			g->computeLetterGrade();

			try {
				String^ sql =
					"INSERT INTO grade (enrollment_id, faculty_id, continuous_assessment_score, exam_score, "
					"total_score, letter_grade, grade_point, date_recorded) "
					"VALUES (@eid, @fid, @ca, @exam, @total, @letter, @gp, @recDate) "
					"ON DUPLICATE KEY UPDATE "
					"faculty_id = @fid, continuous_assessment_score = @ca, exam_score = @exam, "
					"total_score = @total, letter_grade = @letter, grade_point = @gp, date_recorded = @recDate";

				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@eid", selectedEnrollmentId);
				cmd->Parameters->AddWithValue("@fid", loggedInFacultyId);
				cmd->Parameters->AddWithValue("@ca", g->ContinuousAssessmentScore);
				cmd->Parameters->AddWithValue("@exam", g->ExamScore);
				cmd->Parameters->AddWithValue("@total", g->TotalScore);
				cmd->Parameters->AddWithValue("@letter", g->LetterGrade);
				cmd->Parameters->AddWithValue("@gp", g->GradePoint);
				cmd->Parameters->AddWithValue("@recDate", DateTime::Now.Date);

				DatabaseManager::ExecuteNonQuery(cmd);
				RecalculateStudentCgpa(selectedStudentId);

				MessageBox::Show("Grade saved (" + g->LetterGrade + ") and student CGPA updated.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadEnrollmentsForSelectedCourse();
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to save the grade right now. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearFields();
		}
	};
}
