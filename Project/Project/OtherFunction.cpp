#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

//	Таймер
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
		LoadSettings();
	}
}

//	Акаунт с правами Администатора
System::Boolean Project::MyForm::IsAdminUser() {
	if (!currentUserId.HasValue) return false;
	try {
		String^ query = "SELECT [Name_Users] FROM Login WHERE [ID] = @ID";
		SqlCommand^ cmd = gcnew SqlCommand(query, DBconnection);
		cmd->Parameters->AddWithValue("@ID", currentUserId.Value);
		Object^ result = cmd->ExecuteScalar();
		if (result != nullptr && result != DBNull::Value) {
			String^ username = safe_cast<String^>(result);
			return (username->Equals("Admin", StringComparison::OrdinalIgnoreCase));
		}
	}
	catch (Exception^) {
	}
	return false;
}

//	Адаптация приложения при изменениях размеров
System::Void Project::MyForm::MyForm_Resize(System::Object^ sender, System::EventArgs^ e) {
	if (this->Width > 1400) {
		name_post->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
		name_post->Width = 250;
		About_post->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
		About_post->Width = 250;
		Archive_Name->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
		Archive_Name->Width = 250;
		Archive_About->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
		Archive_About->Width = 250;
	}
	else {
		name_post->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
		About_post->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
		Archive_Name->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
		Archive_About->AutoSizeMode = DataGridViewAutoSizeColumnMode::Fill;
	}
}