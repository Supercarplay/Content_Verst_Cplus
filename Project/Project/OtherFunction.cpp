#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

System::Void Project::MyForm::OnRefreshTimerTick(System::Object^ sender, System::EventArgs^ e) {
	if(pictureBox2->Visible==false){
		try {
			bool exists = System::IO::Directory::Exists(serverDir);
		}
		catch (Exception^ ex) {
			MessageBox::Show("Сервер недоступен. Обратитесь к владельцу!");
		}
		SyncDirectories(localDir, serverDir);
		MyForm_Load(sender, e);
	}
}