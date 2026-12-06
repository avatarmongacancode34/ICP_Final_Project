#pragma once

#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "models/Student.h"
#include "models/Faculty.h"
#include "models/Admin.h"
#include "utils/Utils.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmLogin : public System::Windows::Forms::Form
	{
	private:
		static const int MAX_FAILED_ATTEMPTS = 5;
		static const int LOCKOUT_SECONDS = 30;
		int failedAttempts;
		int lockoutSecondsRemaining;
		System::Windows::Forms::Timer^ lockoutTimer;

	public:
		Person^ loggedInUser;

		frmLogin(void)
		{
			InitializeComponent();
			loggedInUser = nullptr;
		}

	protected:
		~frmLogin()
		{
			if (lockoutTimer != nullptr)
			{
				lockoutTimer->Stop();
				delete lockoutTimer;
				lockoutTimer = nullptr;
			}
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::PictureBox^ picLogo;
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::Label^ lblEmail;
	private: System::Windows::Forms::Label^ lblPassword;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::TextBox^ txtPassword;
	private: System::Windows::Forms::CheckBox^ chkShowPassword;
	private: System::Windows::Forms::Button^ btnLogin;
	private: System::Windows::Forms::Button^ btnCancel;

	private:
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->picLogo = (gcnew System::Windows::Forms::PictureBox());
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->chkShowPassword = (gcnew System::Windows::Forms::CheckBox());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picLogo))->BeginInit();
			this->SuspendLayout();
			// 
			// picLogo
			// 
			this->picLogo->BackColor = System::Drawing::Color::Transparent;
			this->picLogo->Location = System::Drawing::Point(155, 18);
			this->picLogo->Name = L"picLogo";
			this->picLogo->Size = System::Drawing::Size(110, 82);
			this->picLogo->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->picLogo->TabIndex = 8;
			this->picLogo->TabStop = false;
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 15, System::Drawing::FontStyle::Bold));
			this->lblTitle->Location = System::Drawing::Point(175, 108);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(142, 28);
			this->lblTitle->TabIndex = 5;
			this->lblTitle->Text = L"Login";
			// 
			// lblEmail
			// 
			this->lblEmail->AutoSize = true;
			this->lblEmail->Location = System::Drawing::Point(45, 158);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->Size = System::Drawing::Size(48, 20);
			this->lblEmail->TabIndex = 6;
			this->lblEmail->Text = L"Email:";
			// 
			// txtEmail
			// 
			this->txtEmail->Location = System::Drawing::Point(135, 155);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(230, 26);
			this->txtEmail->TabIndex = 0;
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Location = System::Drawing::Point(45, 202);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(78, 20);
			this->lblPassword->TabIndex = 7;
			this->lblPassword->Text = L"Password:";
			// 
			// txtPassword
			// 
			this->txtPassword->Location = System::Drawing::Point(135, 199);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(230, 26);
			this->txtPassword->TabIndex = 1;
			this->txtPassword->UseSystemPasswordChar = true;
			// 
			// chkShowPassword
			// 
			this->chkShowPassword->AutoSize = true;
			this->chkShowPassword->Location = System::Drawing::Point(135, 235);
			this->chkShowPassword->Name = L"chkShowPassword";
			this->chkShowPassword->Size = System::Drawing::Size(140, 24);
			this->chkShowPassword->TabIndex = 2;
			this->chkShowPassword->Text = L"Show Password";
			this->chkShowPassword->UseVisualStyleBackColor = true;
			this->chkShowPassword->CheckedChanged += gcnew System::EventHandler(this, &frmLogin::chkShowPassword_CheckedChanged);
			// 
			// btnLogin
			// 
			this->btnLogin->BackColor = System::Drawing::Color::FromArgb(146, 36, 40);
			this->btnLogin->FlatAppearance->BorderSize = 0;
			this->btnLogin->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnLogin->ForeColor = System::Drawing::Color::White;
			this->btnLogin->Location = System::Drawing::Point(135, 278);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->Size = System::Drawing::Size(105, 36);
			this->btnLogin->TabIndex = 3;
			this->btnLogin->Text = L"Login";
			this->btnLogin->UseVisualStyleBackColor = false;
			this->btnLogin->Click += gcnew System::EventHandler(this, &frmLogin::btnLogin_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(260, 278);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(105, 36);
			this->btnCancel->TabIndex = 4;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmLogin::btnCancel_Click);
			// 
			// frmLogin
			// 
			this->AcceptButton = this->btnLogin;
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(420, 345);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnLogin);
			this->Controls->Add(this->chkShowPassword);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->lblEmail);
			this->Controls->Add(this->lblTitle);
			this->Controls->Add(this->picLogo);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmLogin";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS - Login";
			this->Load += gcnew System::EventHandler(this, &frmLogin::frmLogin_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picLogo))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: String^ ResolveAssetPath(String^ fileName) {
		String^ primary = System::IO::Path::Combine(Application::StartupPath, "assets\\" + fileName);
		if (System::IO::File::Exists(primary)) {
			return primary;
		}
		String^ fallback = System::IO::Path::Combine(Application::StartupPath, "asset\\" + fileName);
		if (System::IO::File::Exists(fallback)) {
			return fallback;
		}
		return nullptr;
	}

	private: System::Void frmLogin_Load(System::Object^ sender, System::EventArgs^ e) {
		if (this->DesignMode) return;

		try {
			String^ logoPath = ResolveAssetPath("logo.png");
			if (logoPath != nullptr) {
				picLogo->Image = Image::FromFile(logoPath);
			}

			String^ icoPath = ResolveAssetPath("app.ico");
			if (icoPath != nullptr) {
				this->Icon = gcnew System::Drawing::Icon(icoPath);
			}
			else if (logoPath != nullptr) {
				Bitmap^ bmp = gcnew Bitmap(logoPath);
				try {
					this->Icon = System::Drawing::Icon::FromHandle(bmp->GetHicon());
				}
				finally {
					delete bmp;
				}
			}
		}
		catch (Exception^ ex) {
			System::Diagnostics::Debug::WriteLine(ex->ToString());
		}
	}

	private: System::Void chkShowPassword_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
		txtPassword->UseSystemPasswordChar = !chkShowPassword->Checked;
	}

	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
		this->Close();
	}

	private: System::Void StartLockout() {
		lockoutSecondsRemaining = LOCKOUT_SECONDS;
		btnLogin->Enabled = false;
		btnLogin->Text = "Locked (" + lockoutSecondsRemaining + "s)";

		if (lockoutTimer == nullptr) {
			lockoutTimer = gcnew System::Windows::Forms::Timer();
			lockoutTimer->Interval = 1000;
			lockoutTimer->Tick += gcnew System::EventHandler(this, &frmLogin::lockoutTimer_Tick);
		}
		lockoutTimer->Start();
	}

	private: System::Void lockoutTimer_Tick(System::Object^ sender, System::EventArgs^ e) {
		lockoutSecondsRemaining--;
		if (lockoutSecondsRemaining <= 0) {
			lockoutTimer->Stop();
			failedAttempts = 0;
			btnLogin->Text = L"Login";
			btnLogin->Enabled = true;
		}
		else {
			btnLogin->Text = "Locked (" + lockoutSecondsRemaining + "s)";
		}
	}

	private: System::Void RecordFailedAttempt() {
		failedAttempts++;
		int remaining = MAX_FAILED_ATTEMPTS - failedAttempts;
		if (remaining <= 0) {
			btnLogin->Enabled = false;
			MessageBox::Show(
				"Too many failed login attempts. Please wait 30 seconds before trying again.",
				"Account Temporarily Locked",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			StartLockout();
		}
		else {
			MessageBox::Show(
				"Invalid email or password. " + remaining + " attempt(s) remaining.",
				"Login Failed",
				MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
		if (lockoutSecondsRemaining > 0) {
			return;
		}

		String^ email = txtEmail->Text->Trim();
		String^ password = txtPassword->Text;

		if (String::IsNullOrEmpty(email) || String::IsNullOrEmpty(password)) {
			MessageBox::Show("Please enter both email and password.", "Missing Details",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (!Utils::IsValidEmail(email)) {
			MessageBox::Show("Please enter a valid email address.", "Invalid Email",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			String^ query =
				"SELECT person_id, first_name, last_name, date_of_birth, gender, nationality, "
				"email, phone, password_hash, user_role, account_status "
				"FROM person "
				"WHERE email = @email AND account_status = 'Active'";

			MySqlCommand^ sqlCmd = gcnew MySqlCommand(query);
			sqlCmd->Parameters->AddWithValue("@email", email);

			DataTable^ dt = DatabaseManager::ExecuteQuery(sqlCmd);

			if (dt->Rows->Count != 1) {
				RecordFailedAttempt();
				return;
			}

			DataRow^ row = dt->Rows[0];
			String^ storedHash = row["password_hash"]->ToString();
			if (!Utils::VerifyPassword(password, storedHash)) {
				RecordFailedAttempt();
				return;
			}
			int personId = Convert::ToInt32(row["person_id"]);
			String^ role = row["user_role"]->ToString();

			Person^ user = nullptr;

			if (role == "Student") {
				Student^ s = gcnew Student();
				MySqlCommand^ subCmd = gcnew MySqlCommand(
					"SELECT student_id, program_id, admission_date, expected_graduation_year, "
					"academic_level, enrollment_status, cgpa FROM student WHERE person_id = @pid");
				subCmd->Parameters->AddWithValue("@pid", personId);
				DataTable^ subDt = DatabaseManager::ExecuteQuery(subCmd);

				if (subDt->Rows->Count == 1) {
					DataRow^ r = subDt->Rows[0];
					s->StudentId = Convert::ToInt32(r["student_id"]);
					s->ProgramId = Convert::ToInt32(r["program_id"]);
					if (r["admission_date"] != DBNull::Value) {
						s->AdmissionDate = Convert::ToDateTime(r["admission_date"]);
					}
					s->ExpectedGraduationYear = Convert::ToInt32(r["expected_graduation_year"]);
					s->AcademicLevel = r["academic_level"]->ToString();
					s->EnrollmentStatus = r["enrollment_status"]->ToString();
					if (r["cgpa"] != DBNull::Value) {
						s->CGPA = Convert::ToDouble(r["cgpa"]);
					}
				}
				user = s;
			}
			else if (role == "Faculty") {
				Faculty^ f = gcnew Faculty();
				MySqlCommand^ subCmd = gcnew MySqlCommand(
					"SELECT faculty_id, department_id, academic_rank, specialization, "
					"employment_date, office_location, employment_status FROM faculty WHERE person_id = @pid");
				subCmd->Parameters->AddWithValue("@pid", personId);
				DataTable^ subDt = DatabaseManager::ExecuteQuery(subCmd);

				if (subDt->Rows->Count == 1) {
					DataRow^ r = subDt->Rows[0];
					f->FacultyId = Convert::ToInt32(r["faculty_id"]);
					f->DepartmentId = Convert::ToInt32(r["department_id"]);
					f->AcademicRank = r["academic_rank"]->ToString();
					f->Specialization = r["specialization"]->ToString();
					if (r["employment_date"] != DBNull::Value) {
						f->EmploymentDate = Convert::ToDateTime(r["employment_date"]);
					}
					f->OfficeLocation = r["office_location"]->ToString();
					f->EmploymentStatus = r["employment_status"]->ToString();
				}
				user = f;
			}
			else if (role == "Admin" || role == "Registry" || role == "Finance") {
				Admin^ a = gcnew Admin();
				MySqlCommand^ subCmd = gcnew MySqlCommand(
					"SELECT admin_id, department_id, role_or_position, access_level, employment_status "
					"FROM admin WHERE person_id = @pid");
				subCmd->Parameters->AddWithValue("@pid", personId);
				DataTable^ subDt = DatabaseManager::ExecuteQuery(subCmd);

				if (subDt->Rows->Count == 1) {
					DataRow^ r = subDt->Rows[0];
					a->AdminId = Convert::ToInt32(r["admin_id"]);
					if (r["department_id"] != DBNull::Value) {
						a->DepartmentId = Convert::ToInt32(r["department_id"]);
					}
					a->RoleOrPosition = r["role_or_position"]->ToString();
					a->AccessLevel = r["access_level"]->ToString();
					a->EmploymentStatus = r["employment_status"]->ToString();
				}
				user = a;
			}

			if (user == nullptr) {
				MessageBox::Show("Unrecognized user role: " + role, "Login Failed",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				return;
			}

			// Populate shared Person fields
			user->PersonId = personId;
			user->FirstName = row["first_name"]->ToString();
			user->LastName = row["last_name"]->ToString();
			if (row["date_of_birth"] != DBNull::Value) {
				user->DateOfBirth = Convert::ToDateTime(row["date_of_birth"]);
			}
			user->Gender = row["gender"]->ToString();
			user->Nationality = row["nationality"]->ToString();
			user->Email = row["email"]->ToString();
			user->Phone = row["phone"]->ToString();
			user->UserRole = role;
			user->AccountStatus = row["account_status"]->ToString();

			failedAttempts = 0;
			loggedInUser = user;
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->Close();
		}
		catch (Exception^ ex) {
			System::Diagnostics::Debug::WriteLine(ex->ToString());
			Utils::ShowDatabaseError(ex, "Unable to sign in right now. Please try again.");
		}
	}
	};
}