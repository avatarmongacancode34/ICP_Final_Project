#include "frmLogin.h"
#include "frmMain.h"
#include "frmFaculty.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    while (true) {
        UARMS::frmLogin^ loginForm = gcnew UARMS::frmLogin();
        if (loginForm->ShowDialog() == DialogResult::OK && loginForm->loggedInUser != nullptr) {
            UARMS::frmMain^ mainForm = gcnew UARMS::frmMain(loginForm->loggedInUser);
            Application::Run(mainForm);

            if (!mainForm->IsLoggingOut) {
                break;
            }
        }
        else {
            break;
        }
    }

    return 0;
}