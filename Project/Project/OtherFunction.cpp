#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

System::Void Project::MyForm::OnRefreshTimerTick(System::Object^ sender, System::EventArgs^ e) {
	try {
		bool exists = System::IO::Directory::Exists(serverDir);
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка доступа: " + ex->Message);
	}
	SyncDirectories(localDir, serverDir);
	MyForm_Load(sender, e);
}