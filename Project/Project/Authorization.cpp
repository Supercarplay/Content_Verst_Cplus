#pragma endregion
#include "MyForm.h"

using namespace Project;
using namespace System;
using namespace System::IO;
using namespace System::Security::Cryptography;
using namespace System::Text;

//
//	Хеширование
//
String^ HashPassword(String^ password) {
	String^ salt = "Content_Verst_Salt";
	String^ saltedPassword = password + salt;

	array<Byte>^ bytes = Encoding::UTF8->GetBytes(saltedPassword);
	array<Byte>^ hash = SHA256::Create()->ComputeHash(bytes);

	// Преобразуем байты в строку hex
	StringBuilder^ sb = gcnew StringBuilder();
	for each (Byte b in hash) {
		sb->Append(b.ToString("x2"));
	}
	return sb->ToString();
}

//
//	Акаунт с правами Администатора
//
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
		String^ query = "SELECT [ID], [has_purchased], [Telegram_ID] FROM Login WHERE [Name_Users] = @Login COLLATE Cyrillic_General_CS_AS " 
						"AND[Password_Users] = @Password COLLATE Cyrillic_General_CS_AS";
		SqlCommand^ cmd = gcnew SqlCommand(query, DBconnection);
		cmd->Parameters->AddWithValue("@Login", login);
		String^ passwordHash = HashPassword(password);
		cmd->Parameters->AddWithValue("@Password", passwordHash);
		SqlDataReader^ reader = cmd->ExecuteReader();
		if (reader->Read()) {
			currentUserId = safe_cast<int>(reader["ID"]);
			bool hasPurchased = Convert::ToBoolean(reader["has_purchased"]);
			reader->Close();

			Authorization->Visible = false;
			pictureBox2->Visible = false;
			Buy_Window->Visible = false;
			MyForm_Load(this, gcnew System::EventArgs());
			LoadSettings();
			SyncDirectories(localDir, serverDir);

			if (!hasPurchased) {
				Buy_Window->Visible = true;
				Hello_User->Text = "Здравствуйте!";
				Btnsettings->Enabled = false;
				BtnArchive->Enabled = false;
				button_New_post->Enabled = false;
				Table_post->Enabled = false;
				Archive_Table->Enabled = false;
				BtnArchive->Enabled = false;
				BtnArchive->Visible = false;
				ID_Group_text->Enabled = false;
				Add_bot_settings->Enabled = false;
				SettingsGroup->Height = 216;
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
	
	//Сохранение данных для входа
	String^ authPath = System::IO::Path::Combine(Application::StartupPath, "auth.ini");
	StringBuilder^ content = gcnew StringBuilder();
	content->AppendLine("[Auth]");
	
	if (CheckedSaveLogin->GetItemChecked(0)) {
		content->AppendFormat("Login={0}\r\n", login);
		content->AppendFormat("Password={0}\r\n", password);
		content->AppendFormat("RememberMe=true\r\n");
	}
	else {
		content->AppendFormat("Login={0}\r\n", "Логин");
		content->AppendFormat("Password={0}\r\n", "Пароль");
		content->AppendFormat("RememberMe=false\r\n");
	}
	File::WriteAllText(authPath, content->ToString(), Encoding::UTF8);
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
		String^ passwordHash = HashPassword(password);
		insertCmd->Parameters->AddWithValue("@Password_Users", passwordHash);

		Object^ newUserIdObj = insertCmd->ExecuteScalar();
		if (newUserIdObj != nullptr && newUserIdObj != DBNull::Value) {
			int newUserId = safe_cast<int>(newUserIdObj);

			String^ insertSettingsQuery =	"INSERT INTO UserSettings ("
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

System::Void Project::MyForm::CheckedSaveLogin_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
	int index = CheckedSaveLogin->IndexFromPoint(e->Location);
	if (index != -1) {
		bool current = CheckedSaveLogin->GetItemChecked(index);
		CheckedSaveLogin->SetItemChecked(index, !current);
	}
}