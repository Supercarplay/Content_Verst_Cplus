#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

//
//	Закрытие формы
//
System::Void Project::MyForm::MyForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
	try {
		if (DBconnection != nullptr && DBconnection->State == ConnectionState::Open) {
			DBconnection->Close();
		}
	}
	catch (Exception^) {}
}

//
//	Архив
//
System::Void Project::MyForm::BtnArchive_Click(System::Object^ sender, System::EventArgs^ e) {
	if (Archive_Table->Visible == false) {
		Archive_Table->Visible = true;
		Table_post->Visible = false;
		button_New_post->Visible = false;
		BtnArchive->Text = "Закрыть Архив";
		
	}
	else {
		Archive_Table->Visible = false;
		Table_post->Visible = true;
		button_New_post->Visible = true;
		BtnArchive->Text = "Архив";
	}
}

//
//	Настройки
//
System::Void Project::MyForm::Btnsettings_Click(System::Object^ sender, System::EventArgs^ e) {
	if (SettingsGroup->Visible == false) {
		SettingsGroup->Visible = true;
		Table_post->Enabled = false;
		Archive_Table->Enabled = false;
		button_New_post->Enabled = false;
		Settings = true;
		if (String::IsNullOrWhiteSpace(ID_Group_text->Text)) {
			ID_Group_text->Text = "Введите ID телеграм-канала";
		}
		if (ID_Group_text->Text == "Введите ID телеграм-канала") {
			ID_Group_text->ForeColor = System::Drawing::Color::Gray;
		}
		if (String::IsNullOrWhiteSpace(repeatWord->Text)) {
			repeatWord->Text = "Введите постоянную конечную фразу";
		}
		if (repeatWord->Text == "Введите постоянную конечную фразу") {
			repeatWord->ForeColor = System::Drawing::Color::Gray;
		}
	}
	else {
		SettingsGroup->Visible = false;
		Table_post->Enabled = true;
		Archive_Table->Enabled = true;
		button_New_post->Enabled = true;
		Settings = false;
	}
}

//
// Структура создания новых постов
//
System::Void Project::MyForm::button1_Click(System::Object^ sender, System::EventArgs^ e) {
	if (Panel_New_post->Visible == false) {
		Panel_New_post->Visible = true;
		button_New_post->Text = L"Закрыть окно";
		Table_post->Enabled = false;
		BtnArchive->Enabled = false;
		Btnsettings->Enabled = false;
		CheckApproved->SetItemChecked(0, false);
	}
	else {
		Panel_New_post->Visible = false;
		button_New_post->Text = L"Добавить пост";
		linkFile->Text = L"Ссылка на файл";
		selectedFileForNewPost = nullptr;
		BtnAddFiles->Text = L"Добавить файл";
		Table_post->Enabled = true;
		BtnArchive->Enabled = true;
		Btnsettings->Enabled = true;
		CheckApproved->SetItemChecked(0, false);
	}
}

//
//	Адаптация приложения при изменениях размеров
//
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

//
//	Таймер
//
System::Void Project::MyForm::OnRefreshTimerTick(System::Object^ sender, System::EventArgs^ e) {
	if (pictureBox2->Visible == false) {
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

//
//	Окно покупки
//
System::Void Project::MyForm::BtnClose_buy_wind_Click(System::Object^ sender, System::EventArgs^ e) {
	Buy_Window->Visible = false;
	Btnsettings->Enabled = true;
	BtnArchive->Enabled = true;
	button_New_post->Enabled = true;
	Table_post->Enabled = true;
}
System::Void Project::MyForm::BTN_Buy_Click(System::Object^ sender, System::EventArgs^ e) {
	System::Diagnostics::Process::Start("https://vk.com/shcherbakovdmitrii");
}

//
//	Загрузка сохраннённых данных
//
System::Void Project::MyForm::LoadSavedCredentials() {
	String^ authPath = System::IO::Path::Combine(Application::StartupPath, "auth.ini");

	if (!System::IO::File::Exists(authPath)) {
		CheckedSaveLogin->SetItemChecked(0, false);
		return;
	}

	try {
		array<String^>^ lines = System::IO::File::ReadAllLines(authPath);
		String^ savedLogin = "";
		String^ savedPassword = "";
		bool rememberMe = false;

		for each (String ^ line in lines) {
			if (line->StartsWith("Login=")) {
				savedLogin = line->Substring(6);
			}
			else if (line->StartsWith("Password=")) {
				savedPassword = line->Substring(9);
			}
			else if (line->StartsWith("RememberMe=")) {
				String^ value = line->Substring(11);
				rememberMe = (value == "true");
			}
		}

		Authorization_Login->Text = savedLogin;
		Authorization_Password->Text = savedPassword;
		CheckedSaveLogin->SetItemChecked(0, rememberMe);
	}
	catch (Exception^ ex) {
		CheckedSaveLogin->SetItemChecked(0, false);
	}
}