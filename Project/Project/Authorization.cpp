#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

//
//	Авторизация
//
System::Void Project::MyForm::BTNAuthorization_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ login = Authorization_Login->Text->Trim();
	String^ password = Authorization_Password->Text->Trim();
	

	if (String::IsNullOrWhiteSpace(login) || String::IsNullOrWhiteSpace(password) || (login == "Логин" && password == "Пароль")) {
		MessageBox::Show("Введите логин и пароль.", "Ошибка авторизации", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	try {
		String^ query = "SELECT [ID], [has_purchased], [Telegram_ID] FROM Login WHERE [Name_Users] = @Login AND [Password_Users] = @Password";
		SqlCommand^ cmd = gcnew SqlCommand(query, DBconnection);
		cmd->Parameters->AddWithValue("@Login", login);
		cmd->Parameters->AddWithValue("@Password", password);
		SqlDataReader^ reader = cmd->ExecuteReader();
		if (reader->Read()) {
			currentUserId = safe_cast<int>(reader["ID"]);
			bool hasPurchased = Convert::ToBoolean(reader["has_purchased"]);

			if (reader["Telegram_ID"] == DBNull::Value) {
				currentTelegramID = Nullable<int>();
			}
			else {
				currentTelegramID = safe_cast<int>(reader["Telegram_ID"]);
			}
			reader->Close();

			Authorization->Visible = false;
			pictureBox2->Visible = false;
			Buy_Window->Visible = false;
			MyForm_Load(this, gcnew System::EventArgs());
			LoadSettings();
			SyncDirectories(localDir, serverDir);

			if (!hasPurchased) {
				Buy_Window->Visible = true;
				Hello_User->Text = "Здравствуйте, " + login + "!";
				Btnsettings->Enabled = false;
				BtnArchive->Enabled = false;
				button_New_post->Enabled = false;
				Table_post->Enabled = false;
				Archive_Table->Enabled = false;
				BtnArchive->Enabled = false;
				BtnArchive->Visible = false;
				ID_Group_text->Enabled = false;
				Add_bot_settings->Enabled = false;	
			}
			
			if (currentTelegramID.HasValue) {
				Text_LinkTG->Text = "Аккаунт привязан";
			}else{
				Text_LinkTG->Text = "Аккаунт не привязан";
			}
		}
		else {
			reader->Close();
			MessageBox::Show("Неверный логин или пароль.", "Ошибка авторизации", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка при подключении к базе данных:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
}
System::Void Project::MyForm::Btn_new_user_LinkClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e) {
	Registr_group->Visible = true;
}

System::Void Project::MyForm::SignUp_LinkClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e) {
	Registr_group->Visible = false;
	registr_Login->Clear();
	registr_password->Clear();
	registr_password_repeat->Clear();
}

//
//	Регистрация
//
System::Void Project::MyForm::Btn_registr_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ login = registr_Login->Text->Trim();
	String^ password = registr_password->Text->Trim();
	String^ passwordRepeat = registr_password_repeat->Text->Trim();
	
	if (String::IsNullOrWhiteSpace(login) || String::IsNullOrWhiteSpace(password) || (login == "Логин" && password == "Пароль")) {
		MessageBox::Show("Логин и пароль не могут быть пустыми.", "Ошибка регистрации", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	if (password != passwordRepeat) {
		MessageBox::Show("Пароли не совпадают.", "Ошибка регистрации", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}

	try {
		String^ checkQuery = "SELECT COUNT(*) FROM Login WHERE [Name_Users] = @Login";
		SqlCommand^ checkCmd = gcnew SqlCommand(checkQuery, DBconnection);
		checkCmd->Parameters->AddWithValue("@Login", login);
		Object^ countResult = checkCmd->ExecuteScalar();
		int existingCount = safe_cast<int>(countResult);

		if (existingCount > 0) {
			MessageBox::Show("Пользователь с таким логином уже существует.", "Ошибка регистрации", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		
		String^ insertQuery = "INSERT INTO Login ([Name_Users], [Password_Users], [has_purchased]) VALUES (@Name_Users, @Password_Users, 0); "
			"SELECT CAST(SCOPE_IDENTITY() AS INT);";

		SqlCommand^ insertCmd = gcnew SqlCommand(insertQuery, DBconnection);
		insertCmd->Parameters->AddWithValue("@Name_Users", login);
		insertCmd->Parameters->AddWithValue("@Password_Users", password);

		Object^ newUserIdObj = insertCmd->ExecuteScalar();
		if (newUserIdObj != nullptr && newUserIdObj != DBNull::Value) {
			int newUserId = safe_cast<int>(newUserIdObj);

			String^ insertSettingsQuery = "INSERT INTO UserSettings ("
				"[ID_Users], [Visible_Data], [Visible_Name], [Visible_About], "
				"[Visible_Text], [Visible_Scences], [Visible_Media], [has_Approved]) "
				"VALUES (@ID_Users, 1, 1, 1, 1, 1, 1, 0)";

			SqlCommand^ settingsCmd = gcnew SqlCommand(insertSettingsQuery, DBconnection);
			settingsCmd->Parameters->AddWithValue("@ID_Users", newUserId);
			settingsCmd->ExecuteNonQuery();

			MessageBox::Show("Регистрация прошла успешно! Теперь вы можете войти.", "Успех", MessageBoxButtons::OK, MessageBoxIcon::Information);
			registr_Login->Clear();
			registr_password->Clear();
			registr_password_repeat->Clear();
			Registr_group->Visible = false;
		}
		else {
			MessageBox::Show("Не удалось создать пользователя.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка при регистрации:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
}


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