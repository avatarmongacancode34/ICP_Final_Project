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

	public ref class frmAssignCourses : public System::Windows::Forms::Form
	{
	private:
		int selectedFacultyId;
		int selectedCourseId;
		int selectedSemesterId;
		bool isLoading;

	public:
		frmAssignCourses(void)
		{
			InitializeComponent();
			selectedFacultyId = 0;
			selectedCourseId = 0;
			selectedSemesterId = 0;
			isLoading = false;
		}

	protected:
		~frmAssignCourses()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// Filter controls
		System::Windows::Forms::Label^ lblFilterSemester;
		System::Windows::Forms::ComboBox^ cmbFilterSemester;
		System::Windows::Forms::Label^ lblSearch;
		System::Windows::Forms::TextBox^ txtSearch;
		System::Windows::Forms::Button^ btnSearch;
		System::Windows::Forms::Button^ btnRefresh;

		// Grid
		System::Windows::Forms::DataGridView^ dgvAssignments;

		// Assignment inputs
		System::Windows::Forms::Label^ lblSemester;
		System::Windows::Forms::ComboBox^ cmbSemester;
		System::Windows::Forms::Label^ lblFaculty;
		System::Windows::Forms::ComboBox^ cmbFaculty;
		System::Windows::Forms::Label^ lblCourse;
		System::Windows::Forms::ComboBox^ cmbCourse;

		// Action buttons
		System::Windows::Forms::Button^ btnAssign;
		System::Windows::Forms::Button^ btnRemove;
		System::Windows::Forms::Button^ btnClear;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblFilterSemester = (gcnew System::Windows::Forms::Label());
			this->cmbFilterSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->dgvAssignments = (gcnew System::Windows::Forms::DataGridView());

			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblFaculty = (gcnew System::Windows::Forms::Label());
			this->cmbFaculty = (gcnew System::Windows::Forms::ComboBox());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->cmbCourse = (gcnew System::Windows::Forms::ComboBox());

			this->btnAssign = (gcnew System::Windows::Forms::Button());
			this->btnRemove = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAssignments))->BeginInit();
			this->SuspendLayout();

			// Filter / Search Bar
			this->lblFilterSemester->AutoSize = true;
			this->lblFilterSemester->Location = System::Drawing::Point(15, 18);
			this->lblFilterSemester->Name = L"lblFilterSemester";
			this->lblFilterSemester->Text = L"Semester:";

			this->cmbFilterSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbFilterSemester->Location = System::Drawing::Point(90, 15);
			this->cmbFilterSemester->Name = L"cmbFilterSemester";
			this->cmbFilterSemester->Size = System::Drawing::Size(185, 28);
			this->cmbFilterSemester->TabIndex = 0;
			this->cmbFilterSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmAssignCourses::cmbFilterSemester_SelectedIndexChanged);

			this->lblSearch->AutoSize = true;
			this->lblSearch->Location = System::Drawing::Point(285, 18);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Text = L"Search:";

			this->txtSearch->Location = System::Drawing::Point(345, 15);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(185, 26);
			this->txtSearch->TabIndex = 1;

			this->btnSearch->Location = System::Drawing::Point(540, 14);
			this->btnSearch->Name = L"btnSearch";
			this->btnSearch->Size = System::Drawing::Size(85, 28);
			this->btnSearch->TabIndex = 2;
			this->btnSearch->Text = L"Search";
			this->btnSearch->UseVisualStyleBackColor = true;
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmAssignCourses::btnSearch_Click);

			this->btnRefresh->Location = System::Drawing::Point(635, 14);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(90, 28);
			this->btnRefresh->TabIndex = 3;
			this->btnRefresh->Text = L"Show All";
			this->btnRefresh->UseVisualStyleBackColor = true;
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmAssignCourses::btnRefresh_Click);

			// DataGridView
			this->dgvAssignments->AllowUserToAddRows = false;
			this->dgvAssignments->AllowUserToDeleteRows = false;
			this->dgvAssignments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dgvAssignments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAssignments->Location = System::Drawing::Point(15, 52);
			this->dgvAssignments->MultiSelect = false;
			this->dgvAssignments->Name = L"dgvAssignments";
			this->dgvAssignments->ReadOnly = true;
			this->dgvAssignments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAssignments->Size = System::Drawing::Size(600, 440);
			this->dgvAssignments->TabIndex = 4;
			this->dgvAssignments->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAssignCourses::dgvAssignments_CellClick);

			// Assignment Inputs
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(630, 58);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Text = L"Semester:";

			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->Location = System::Drawing::Point(715, 55);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(270, 28);
			this->cmbSemester->TabIndex = 5;

			this->lblFaculty->AutoSize = true;
			this->lblFaculty->Location = System::Drawing::Point(630, 102);
			this->lblFaculty->Name = L"lblFaculty";
			this->lblFaculty->Text = L"Faculty:";

			this->cmbFaculty->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbFaculty->Location = System::Drawing::Point(715, 99);
			this->cmbFaculty->Name = L"cmbFaculty";
			this->cmbFaculty->Size = System::Drawing::Size(270, 28);
			this->cmbFaculty->TabIndex = 6;

			this->lblCourse->AutoSize = true;
			this->lblCourse->Location = System::Drawing::Point(630, 146);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->Text = L"Course:";

			this->cmbCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCourse->Location = System::Drawing::Point(715, 143);
			this->cmbCourse->Name = L"cmbCourse";
			this->cmbCourse->Size = System::Drawing::Size(270, 28);
			this->cmbCourse->TabIndex = 7;

			// Action Buttons
			this->btnAssign->Location = System::Drawing::Point(630, 205);
			this->btnAssign->Name = L"btnAssign";
			this->btnAssign->Size = System::Drawing::Size(172, 34);
			this->btnAssign->TabIndex = 8;
			this->btnAssign->Text = L"Assign Course";
			this->btnAssign->UseVisualStyleBackColor = true;
			this->btnAssign->Click += gcnew System::EventHandler(this, &frmAssignCourses::btnAssign_Click);

			this->btnRemove->Location = System::Drawing::Point(813, 205);
			this->btnRemove->Name = L"btnRemove";
			this->btnRemove->Size = System::Drawing::Size(172, 34);
			this->btnRemove->TabIndex = 9;
			this->btnRemove->Text = L"Remove Selected";
			this->btnRemove->UseVisualStyleBackColor = true;
			this->btnRemove->Click += gcnew System::EventHandler(this, &frmAssignCourses::btnRemove_Click);

			this->btnClear->Location = System::Drawing::Point(630, 250);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(355, 34);
			this->btnClear->TabIndex = 10;
			this->btnClear->Text = L"Clear Selection";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAssignCourses::btnClear_Click);

			// Form
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1005, 510);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnRemove);
			this->Controls->Add(this->btnAssign);
			this->Controls->Add(this->cmbCourse);
			this->Controls->Add(this->lblCourse);
			this->Controls->Add(this->cmbFaculty);
			this->Controls->Add(this->lblFaculty);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->dgvAssignments);
			this->Controls->Add(this->btnRefresh);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->cmbFilterSemester);
			this->Controls->Add(this->lblFilterSemester);
			this->Name = L"frmAssignCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Assign Faculty Courses";
			this->Load += gcnew System::EventHandler(this, &frmAssignCourses::frmAssignCourses_Load);

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAssignments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadDropdowns() {
			isLoading = true;
			try {
				// Semesters for assignment
				MySqlCommand^ semCmd = gcnew MySqlCommand(
					"SELECT semester_id, CONCAT(academic_year, ' - ', semester_name, IF(is_current, ' (Current)', '')) AS label, is_current "
					"FROM semester ORDER BY is_current DESC, start_date DESC");
				DataTable^ semDt = DatabaseManager::ExecuteQuery(semCmd);
				cmbSemester->DataSource = semDt;
				cmbSemester->DisplayMember = "label";
				cmbSemester->ValueMember = "semester_id";

				// Semesters for filter (with All option)
				DataTable^ filterDt = semDt->Copy();
				DataRow^ allRow = filterDt->NewRow();
				int allId = 0;
				allRow["semester_id"] = allId;
				allRow["label"] = "(All Semesters)";
				allRow["is_current"] = false;
				filterDt->Rows->InsertAt(allRow, 0);
				cmbFilterSemester->DataSource = filterDt;
				cmbFilterSemester->DisplayMember = "label";
				cmbFilterSemester->ValueMember = "semester_id";

				// Active faculty
				MySqlCommand^ facCmd = gcnew MySqlCommand(
					"SELECT f.faculty_id, CONCAT(p.first_name, ' ', p.last_name, ' (', d.department_code, ')') AS label "
					"FROM faculty f "
					"INNER JOIN person p ON f.person_id = p.person_id "
					"INNER JOIN department d ON f.department_id = d.department_id "
					"WHERE p.account_status = 'Active' "
					"ORDER BY p.first_name, p.last_name");
				DataTable^ facDt = DatabaseManager::ExecuteQuery(facCmd);
				cmbFaculty->DataSource = facDt;
				cmbFaculty->DisplayMember = "label";
				cmbFaculty->ValueMember = "faculty_id";

				// Active courses
				MySqlCommand^ courseCmd = gcnew MySqlCommand(
					"SELECT course_id, CONCAT(course_code, ' - ', course_title) AS label "
					"FROM course WHERE is_active = TRUE ORDER BY course_code");
				DataTable^ courseDt = DatabaseManager::ExecuteQuery(courseCmd);
				cmbCourse->DataSource = courseDt;
				cmbCourse->DisplayMember = "label";
				cmbCourse->ValueMember = "course_id";
			}
			finally {
				isLoading = false;
			}
		}

		int GetFilterSemesterId() {
			if (!Utils::HasSelectedValue(cmbFilterSemester)) {
				return 0;
			}
			return Convert::ToInt32(cmbFilterSemester->SelectedValue);
		}

		void LoadAssignments(String^ searchTerm) {
			int filterSemId = GetFilterSemesterId();

			String^ query =
				"SELECT fc.faculty_id, fc.course_id, fc.semester_id, "
				"s.academic_year, s.semester_name, "
				"CONCAT(p.first_name, ' ', p.last_name) AS faculty_name, "
				"f.academic_rank, c.course_code, c.course_title, c.credit_hours "
				"FROM faculty_course fc "
				"INNER JOIN faculty f ON fc.faculty_id = f.faculty_id "
				"INNER JOIN person p ON f.person_id = p.person_id "
				"INNER JOIN course c ON fc.course_id = c.course_id "
				"INNER JOIN semester s ON fc.semester_id = s.semester_id "
				"WHERE (@semId = 0 OR fc.semester_id = @semId) "
				"AND (@search = '' OR p.first_name LIKE @like OR p.last_name LIKE @like "
				"OR c.course_code LIKE @like OR c.course_title LIKE @like) "
				"ORDER BY s.start_date DESC, c.course_code ASC";

			MySqlCommand^ cmd = gcnew MySqlCommand(query);
			cmd->Parameters->AddWithValue("@semId", filterSemId);
			cmd->Parameters->AddWithValue("@search", searchTerm);
			cmd->Parameters->AddWithValue("@like", "%" + searchTerm + "%");

			DataTable^ dt = DatabaseManager::ExecuteQuery(cmd);
			dgvAssignments->DataSource = dt;

			if (dgvAssignments->Columns->Contains("faculty_id")) {
				dgvAssignments->Columns["faculty_id"]->Visible = false;
			}
			if (dgvAssignments->Columns->Contains("course_id")) {
				dgvAssignments->Columns["course_id"]->Visible = false;
			}
			if (dgvAssignments->Columns->Contains("semester_id")) {
				dgvAssignments->Columns["semester_id"]->Visible = false;
			}
		}

		void ClearSelection() {
			selectedFacultyId = 0;
			selectedCourseId = 0;
			selectedSemesterId = 0;
		}

		System::Void frmAssignCourses_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;
			try {
				LoadDropdowns();
				ClearSelection();
				LoadAssignments("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to load course assignments. Please try again.");
			}
		}

		System::Void cmbFilterSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
			if (isLoading || this->DesignMode) return;
			try {
				LoadAssignments(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to filter assignments. Please try again.");
			}
		}

		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			try {
				LoadAssignments(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to search assignments. Please try again.");
			}
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
			txtSearch->Clear();
			try {
				LoadDropdowns();
				ClearSelection();
				LoadAssignments("");
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to refresh assignments. Please try again.");
			}
		}

		System::Void dgvAssignments_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
			if (e->RowIndex < 0) return;

			DataGridViewRow^ row = dgvAssignments->Rows[e->RowIndex];
			selectedFacultyId = Convert::ToInt32(row->Cells["faculty_id"]->Value);
			selectedCourseId = Convert::ToInt32(row->Cells["course_id"]->Value);
			selectedSemesterId = Convert::ToInt32(row->Cells["semester_id"]->Value);

			cmbSemester->SelectedValue = selectedSemesterId;
			cmbFaculty->SelectedValue = selectedFacultyId;
			cmbCourse->SelectedValue = selectedCourseId;
		}

		System::Void btnAssign_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!Utils::HasSelectedValue(cmbSemester) ||
				!Utils::HasSelectedValue(cmbFaculty) ||
				!Utils::HasSelectedValue(cmbCourse)) {
				MessageBox::Show("Please select a semester, faculty member, and course.", "Validation",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			try {
				String^ sql =
					"INSERT INTO faculty_course (faculty_id, course_id, semester_id) "
					"VALUES (@fid, @cid, @sid)";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@fid", Convert::ToInt32(cmbFaculty->SelectedValue));
				cmd->Parameters->AddWithValue("@cid", Convert::ToInt32(cmbCourse->SelectedValue));
				cmd->Parameters->AddWithValue("@sid", Convert::ToInt32(cmbSemester->SelectedValue));

				DatabaseManager::ExecuteNonQuery(cmd);
				MessageBox::Show("Course assigned to faculty member.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearSelection();
				LoadAssignments(txtSearch->Text->Trim());
			}
			catch (MySqlException^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to assign the course right now. Please try again.",
					"This faculty member is already assigned to that course in the selected semester.", nullptr);
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "An unexpected error occurred while assigning the course. Please try again.");
			}
		}

		System::Void btnRemove_Click(System::Object^ sender, System::EventArgs^ e) {
			if (selectedFacultyId == 0 || selectedCourseId == 0 || selectedSemesterId == 0) {
				MessageBox::Show("Select an assignment from the table first.", "No Selection",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (MessageBox::Show("Remove this course assignment?", "Confirm Remove",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
				return;
			}

			try {
				String^ sql =
					"DELETE FROM faculty_course "
					"WHERE faculty_id = @fid AND course_id = @cid AND semester_id = @sid";
				MySqlCommand^ cmd = gcnew MySqlCommand(sql);
				cmd->Parameters->AddWithValue("@fid", selectedFacultyId);
				cmd->Parameters->AddWithValue("@cid", selectedCourseId);
				cmd->Parameters->AddWithValue("@sid", selectedSemesterId);
				DatabaseManager::ExecuteNonQuery(cmd);

				MessageBox::Show("Assignment removed.", "Success",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearSelection();
				LoadAssignments(txtSearch->Text->Trim());
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
				Utils::ShowDatabaseError(ex, "Unable to remove the assignment right now. Please try again.");
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
			ClearSelection();
		}
	};
}
