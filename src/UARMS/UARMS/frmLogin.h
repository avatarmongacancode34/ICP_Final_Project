#pragma once

#include "core/DatabaseManager.h"
#include "core/Person.h"
#include "models/Student.h"
#include "models/Faculty.h"
#include "models/Admin.h"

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
			if (components)
			{
				delete components;
			}
		}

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
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->chkShowPassword = (gcnew System::Windows::Forms::CheckBox());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 15, System::Drawing::FontStyle::Bold));
			this->lblTitle->Location = System::Drawing::Point(135, 24);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(142, 28);
			this->lblTitle->TabIndex = 5;
			this->lblTitle->Text = L"Login";
			// 
			// lblEmail
			// 
			this->lblEmail->AutoSize = true;
			this->lblEmail->Location = System::Drawing::Point(45, 78);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->Size = System::Drawing::Size(48, 20);
			this->lblEmail->TabIndex = 6;
			this->lblEmail->Text = L"Email:";
			// 
			// txtEmail
			// 
			this->txtEmail->Location = System::Drawing::Point(135, 75);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(230, 26);
			this->txtEmail->TabIndex = 0;
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Location = System::Drawing::Point(45, 122);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(78, 20);
			this->lblPassword->TabIndex = 7;
			this->lblPassword->Text = L"Password:";
			// 
			// txtPassword
			// 
			this->txtPassword->Location = System::Drawing::Point(135, 119);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(230, 26);
			this->txtPassword->TabIndex = 1;
			this->txtPassword->UseSystemPasswordChar = true;
			// 
			// chkShowPassword
			// 
			this->chkShowPassword->AutoSize = true;
			this->chkShowPassword->Location = System::Drawing::Point(135, 155);
			this->chkShowPassword->Name = L"chkShowPassword";
			this->chkShowPassword->Size = System::Drawing::Size(140, 24);
			this->chkShowPassword->TabIndex = 2;
			this->chkShowPassword->Text = L"Show Password";
			this->chkShowPassword->UseVisualStyleBackColor = true;
			this->chkShowPassword->CheckedChanged += gcnew System::EventHandler(this, &frmLogin::chkShowPassword_CheckedChanged);
			// 
			// btnLogin
			// 
			this->btnLogin->Location = System::Drawing::Point(135, 200);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->Size = System::Drawing::Size(105, 34);
			this->btnLogin->TabIndex = 3;
			this->btnLogin->Text = L"Login";
			this->btnLogin->UseVisualStyleBackColor = true;
			this->btnLogin->Click += gcnew System::EventHandler(this, &frmLogin::btnLogin_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(260, 200);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(105, 34);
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
			this->ClientSize = System::Drawing::Size(420, 275);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnLogin);
			this->Controls->Add(this->chkShowPassword);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->lblEmail);
			this->Controls->Add(this->lblTitle);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmLogin";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS - Login";
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void chkShowPassword_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
		txtPassword->UseSystemPasswordChar = !chkShowPassword->Checked;
	}

	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
		this->Close();
	}

	private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ email = txtEmail->Text->Trim();
		String^ password = txtPassword->Text;

		if (String::IsNullOrEmpty(email) || String::IsNullOrEmpty(password)) {
			MessageBox::Show("Please enter both email and password.", "Missing Details",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			String^ query =
				"SELECT person_id, first_name, last_name, date_of_birth, gender, nationality, "
				"email, phone, password_hash, user_role, account_status "
				"FROM person "
				"WHERE email = @email AND password_hash = @password AND account_status = 'Active'";

			MySqlCommand^ sqlCmd = gcnew MySqlCommand(query);
			sqlCmd->Parameters->AddWithValue("@email", email);
			sqlCmd->Parameters->AddWithValue("@password", password);

			DataTable^ dt = DatabaseManager::ExecuteQuery(sqlCmd);

			if (dt->Rows->Count != 1) {
				MessageBox::Show("Invalid email or password, or account is inactive.", "Login Failed",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				return;
			}

			DataRow^ row = dt->Rows[0];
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

			loggedInUser = user;
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->Close();
		}
		catch (Exception^ ex) {
			MessageBox::Show("Database error: " + ex->Message, "Error",
				MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
	};
}