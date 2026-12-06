#pragma once

#include "core/Person.h"
#include "frmUsers.h"
#include "frmDepartments.h"
#include "frmPrograms.h"
#include "frmSemesters.h"
#include "frmCourses.h"
#include "frmStudents.h"
#include "frmFaculty.h"
#include "frmAssignCourses.h"
#include "frmFees.h"
#include "frmPayments.h"
#include "frmMyCourses.h"
#include "frmEnterGrades.h"
#include "frmRegisterCourses.h"
#include "frmTranscript.h"
#include "frmStudentFees.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmMain : public System::Windows::Forms::Form
	{
	private:
		Person^ currentUser;
		bool isLoggingOut;

	public:
		// Parameterless constructor required by the Visual Studio Form Designer
		frmMain(void)
		{
			InitializeComponent();
			currentUser = nullptr;
			isLoggingOut = false;
		}

		frmMain(Person^ user)
		{
			InitializeComponent();
			currentUser = user;
			isLoggingOut = false;
			ConfigureRoleAccess();
		}

		property bool IsLoggingOut {
			bool get() { return isLoggingOut; }
		}

	protected:
		~frmMain()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::MenuStrip^ menuStrip1;
		System::Windows::Forms::StatusStrip^ statusStrip1;
		System::Windows::Forms::ToolStripStatusLabel^ lblStatusUser;

		// Top-level menus
		System::Windows::Forms::ToolStripMenuItem^ mnuFile;
		System::Windows::Forms::ToolStripMenuItem^ mnuSystemSetup;
		System::Windows::Forms::ToolStripMenuItem^ mnuRegistry;
		System::Windows::Forms::ToolStripMenuItem^ mnuFinance;
		System::Windows::Forms::ToolStripMenuItem^ mnuFaculty;
		System::Windows::Forms::ToolStripMenuItem^ mnuStudent;

		// File items
		System::Windows::Forms::ToolStripMenuItem^ mnuLogout;
		System::Windows::Forms::ToolStripMenuItem^ mnuExit;

		// System Setup items (Admin)
		System::Windows::Forms::ToolStripMenuItem^ mnuManageUsers;
		System::Windows::Forms::ToolStripMenuItem^ mnuDepartments;
		System::Windows::Forms::ToolStripMenuItem^ mnuPrograms;
		System::Windows::Forms::ToolStripMenuItem^ mnuSemesters;
		System::Windows::Forms::ToolStripMenuItem^ mnuCourses;

		// Registry items (Admin, Registry)
		System::Windows::Forms::ToolStripMenuItem^ mnuManageStudents;
		System::Windows::Forms::ToolStripMenuItem^ mnuManageFaculty;
		System::Windows::Forms::ToolStripMenuItem^ mnuAssignCourses;

		// Finance items (Admin, Finance)
		System::Windows::Forms::ToolStripMenuItem^ mnuManageFees;
		System::Windows::Forms::ToolStripMenuItem^ mnuRecordPayments;

		// Faculty items (Faculty)
		System::Windows::Forms::ToolStripMenuItem^ mnuMyCourses;
		System::Windows::Forms::ToolStripMenuItem^ mnuEnterGrades;

		// Student items (Student)
		System::Windows::Forms::ToolStripMenuItem^ mnuRegisterCourses;
		System::Windows::Forms::ToolStripMenuItem^ mnuViewTranscript;
		System::Windows::Forms::ToolStripMenuItem^ mnuViewFees;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
			this->lblStatusUser = (gcnew System::Windows::Forms::ToolStripStatusLabel());

			this->mnuFile = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuLogout = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuExit = (gcnew System::Windows::Forms::ToolStripMenuItem());

			this->mnuSystemSetup = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuManageUsers = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuDepartments = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuPrograms = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSemesters = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());

			this->mnuRegistry = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuManageStudents = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuManageFaculty = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuAssignCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());

			this->mnuFinance = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuManageFees = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuRecordPayments = (gcnew System::Windows::Forms::ToolStripMenuItem());

			this->mnuFaculty = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuEnterGrades = (gcnew System::Windows::Forms::ToolStripMenuItem());

			this->mnuStudent = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuRegisterCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuViewTranscript = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuViewFees = (gcnew System::Windows::Forms::ToolStripMenuItem());

			this->menuStrip1->SuspendLayout();
			this->statusStrip1->SuspendLayout();
			this->SuspendLayout();

			//
			// menuStrip1
			//
			this->menuStrip1->Items->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(6) {
				this->mnuFile,
					this->mnuSystemSetup,
					this->mnuRegistry,
					this->mnuFinance,
					this->mnuFaculty,
					this->mnuStudent
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1024, 28);
			this->menuStrip1->TabIndex = 0;

			// File
			this->mnuFile->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2) {
				this->mnuLogout,
					this->mnuExit
			});
			this->mnuFile->Name = L"mnuFile";
			this->mnuFile->Text = L"File";

			this->mnuLogout->Name = L"mnuLogout";
			this->mnuLogout->Text = L"Logout";
			this->mnuLogout->Click += gcnew System::EventHandler(this, &frmMain::mnuLogout_Click);

			this->mnuExit->Name = L"mnuExit";
			this->mnuExit->Text = L"Exit";
			this->mnuExit->Click += gcnew System::EventHandler(this, &frmMain::mnuExit_Click);

			// System Setup (Admin)
			this->mnuSystemSetup->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(5) {
				this->mnuManageUsers,
					this->mnuDepartments,
					this->mnuPrograms,
					this->mnuSemesters,
					this->mnuCourses
			});
			this->mnuSystemSetup->Name = L"mnuSystemSetup";
			this->mnuSystemSetup->Text = L"System Setup";

			this->mnuManageUsers->Name = L"mnuManageUsers";
			this->mnuManageUsers->Text = L"Manage Staff / Users";
			this->mnuManageUsers->Click += gcnew System::EventHandler(this, &frmMain::mnuManageUsers_Click);

			this->mnuDepartments->Name = L"mnuDepartments";
			this->mnuDepartments->Text = L"Departments";
			this->mnuDepartments->Click += gcnew System::EventHandler(this, &frmMain::mnuDepartments_Click);

			this->mnuPrograms->Name = L"mnuPrograms";
			this->mnuPrograms->Text = L"Programs";
			this->mnuPrograms->Click += gcnew System::EventHandler(this, &frmMain::mnuPrograms_Click);

			this->mnuSemesters->Name = L"mnuSemesters";
			this->mnuSemesters->Text = L"Semesters";
			this->mnuSemesters->Click += gcnew System::EventHandler(this, &frmMain::mnuSemesters_Click);

			this->mnuCourses->Name = L"mnuCourses";
			this->mnuCourses->Text = L"Courses";
			this->mnuCourses->Click += gcnew System::EventHandler(this, &frmMain::mnuCourses_Click);

			// Registry (Admin, Registry)
			this->mnuRegistry->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(3) {
				this->mnuManageStudents,
					this->mnuManageFaculty,
					this->mnuAssignCourses
			});
			this->mnuRegistry->Name = L"mnuRegistry";
			this->mnuRegistry->Text = L"Registry";

			this->mnuManageStudents->Name = L"mnuManageStudents";
			this->mnuManageStudents->Text = L"Manage Students";
			this->mnuManageStudents->Click += gcnew System::EventHandler(this, &frmMain::mnuManageStudents_Click);

			this->mnuManageFaculty->Name = L"mnuManageFaculty";
			this->mnuManageFaculty->Text = L"Manage Faculty";
			this->mnuManageFaculty->Click += gcnew System::EventHandler(this, &frmMain::mnuManageFaculty_Click);

			this->mnuAssignCourses->Name = L"mnuAssignCourses";
			this->mnuAssignCourses->Text = L"Assign Faculty Courses";
			this->mnuAssignCourses->Click += gcnew System::EventHandler(this, &frmMain::mnuAssignCourses_Click);

			// Finance (Admin, Finance)
			this->mnuFinance->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2) {
				this->mnuManageFees,
					this->mnuRecordPayments
			});
			this->mnuFinance->Name = L"mnuFinance";
			this->mnuFinance->Text = L"Finance";

			this->mnuManageFees->Name = L"mnuManageFees";
			this->mnuManageFees->Text = L"Manage Fees";
			this->mnuManageFees->Click += gcnew System::EventHandler(this, &frmMain::mnuManageFees_Click);

			this->mnuRecordPayments->Name = L"mnuRecordPayments";
			this->mnuRecordPayments->Text = L"Record Payments";
			this->mnuRecordPayments->Click += gcnew System::EventHandler(this, &frmMain::mnuRecordPayments_Click);

			// Faculty (Faculty)
			this->mnuFaculty->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2) {
				this->mnuMyCourses,
					this->mnuEnterGrades
			});
			this->mnuFaculty->Name = L"mnuFaculty";
			this->mnuFaculty->Text = L"Faculty";

			this->mnuMyCourses->Name = L"mnuMyCourses";
			this->mnuMyCourses->Text = L"My Assigned Courses";
			this->mnuMyCourses->Click += gcnew System::EventHandler(this, &frmMain::mnuMyCourses_Click);

			this->mnuEnterGrades->Name = L"mnuEnterGrades";
			this->mnuEnterGrades->Text = L"Enter Grades";
			this->mnuEnterGrades->Click += gcnew System::EventHandler(this, &frmMain::mnuEnterGrades_Click);

			// Student (Student)
			this->mnuStudent->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(3) {
				this->mnuRegisterCourses,
					this->mnuViewTranscript,
					this->mnuViewFees
			});
			this->mnuStudent->Name = L"mnuStudent";
			this->mnuStudent->Text = L"Student";

			this->mnuRegisterCourses->Name = L"mnuRegisterCourses";
			this->mnuRegisterCourses->Text = L"Register Courses";
			this->mnuRegisterCourses->Click += gcnew System::EventHandler(this, &frmMain::mnuRegisterCourses_Click);

			this->mnuViewTranscript->Name = L"mnuViewTranscript";
			this->mnuViewTranscript->Text = L"View Grades / Transcript";
			this->mnuViewTranscript->Click += gcnew System::EventHandler(this, &frmMain::mnuViewTranscript_Click);

			this->mnuViewFees->Name = L"mnuViewFees";
			this->mnuViewFees->Text = L"View Fees";
			this->mnuViewFees->Click += gcnew System::EventHandler(this, &frmMain::mnuViewFees_Click);

			//
			// statusStrip1
			//
			this->statusStrip1->Items->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(1) {
				this->lblStatusUser
			});
			this->statusStrip1->Location = System::Drawing::Point(0, 614);
			this->statusStrip1->Name = L"statusStrip1";
			this->statusStrip1->Size = System::Drawing::Size(1024, 26);

			this->lblStatusUser->Name = L"lblStatusUser";
			this->lblStatusUser->Text = L"Not logged in";

			//
			// frmMain
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1024, 640);
			this->Controls->Add(this->statusStrip1);
			this->Controls->Add(this->menuStrip1);
			this->IsMdiContainer = true;
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"frmMain";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS - University Academic Records Management System";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->Load += gcnew System::EventHandler(this, &frmMain::frmMain_Load);

			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->statusStrip1->ResumeLayout(false);
			this->statusStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		String^ ResolveAssetPath(String^ fileName) {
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

		System::Void frmMain_Load(System::Object^ sender, System::EventArgs^ e) {
			if (this->DesignMode) return;

			try {
				String^ icoPath = ResolveAssetPath("app.ico");
				if (icoPath != nullptr) {
					this->Icon = gcnew System::Drawing::Icon(icoPath);
				}
				else {
					String^ logoPath = ResolveAssetPath("logo.png");
					if (logoPath != nullptr) {
						Bitmap^ bmp = gcnew Bitmap(logoPath);
						try {
							this->Icon = System::Drawing::Icon::FromHandle(bmp->GetHicon());
						}
						finally {
							delete bmp;
						}
					}
				}

				String^ campusPath = ResolveAssetPath("campus.jpg");
				if (campusPath == nullptr) {
					campusPath = ResolveAssetPath("campus.jpeg");
				}
				if (campusPath != nullptr) {
					for each (Control ^ ctrl in this->Controls) {
						MdiClient^ mdiClient = dynamic_cast<MdiClient^>(ctrl);
						if (mdiClient != nullptr) {
							mdiClient->BackgroundImage = Image::FromFile(campusPath);
							mdiClient->BackgroundImageLayout = ImageLayout::Stretch;
							break;
						}
					}
				}
			}
			catch (Exception^ ex) {
				System::Diagnostics::Debug::WriteLine(ex->ToString());
			}
		}

		void ConfigureRoleAccess() {
			mnuSystemSetup->Visible = false;
			mnuRegistry->Visible = false;
			mnuFinance->Visible = false;
			mnuFaculty->Visible = false;
			mnuStudent->Visible = false;

			if (currentUser == nullptr) return;

			String^ role = currentUser->getRole();
			lblStatusUser->Text = "Logged in as: " + currentUser->getFullName() + " (" + role + ")";

			if (role == "Admin") {
				mnuSystemSetup->Visible = true;
				mnuRegistry->Visible = true;
				mnuFinance->Visible = true;
			}
			else if (role == "Registry") {
				mnuRegistry->Visible = true;
			}
			else if (role == "Finance") {
				mnuFinance->Visible = true;
			}
			else if (role == "Faculty") {
				mnuFaculty->Visible = true;
			}
			else if (role == "Student") {
				mnuStudent->Visible = true;
			}
		}

		// Reusable helper so clicking a menu item focuses an open form instead of opening duplicates
		void OpenChildForm(Form^ childForm) {
			for each (Form ^ f in this->MdiChildren) {
				if (f->GetType() == childForm->GetType()) {
					f->Activate();
					return;
				}
			}
			childForm->MdiParent = this;
			childForm->StartPosition = FormStartPosition::CenterScreen;
			childForm->Show();
		}

		System::Void mnuLogout_Click(System::Object^ sender, System::EventArgs^ e) {
			isLoggingOut = true;
			this->Close();
		}

		System::Void mnuExit_Click(System::Object^ sender, System::EventArgs^ e) {
			isLoggingOut = false;
			this->Close();
		}

		System::Void mnuManageUsers_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmUsers(currentUser));
		}

		System::Void mnuDepartments_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmDepartments());
		}

		System::Void mnuPrograms_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmPrograms());
		}

		System::Void mnuSemesters_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmSemesters());
		}

		System::Void mnuCourses_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmCourses());
		}

		System::Void mnuManageStudents_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmStudents());
		}

		System::Void mnuManageFaculty_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmFaculty());
		}

		System::Void mnuAssignCourses_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmAssignCourses());
		}

		System::Void mnuManageFees_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmFees());
		}

		System::Void mnuRecordPayments_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmPayments(currentUser));
		}

		System::Void mnuMyCourses_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmMyCourses(currentUser));
		}

		System::Void mnuEnterGrades_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmEnterGrades(currentUser));
		}

		System::Void mnuRegisterCourses_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmRegisterCourses(currentUser));
		}

		System::Void mnuViewTranscript_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmTranscript(currentUser));
		}

		System::Void mnuViewFees_Click(System::Object^ sender, System::EventArgs^ e) {
			OpenChildForm(gcnew frmStudentFees(currentUser));
		}
	};
}