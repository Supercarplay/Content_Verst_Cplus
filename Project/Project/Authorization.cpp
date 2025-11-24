#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

//
//	Авторизация и регистрация
//
System::Void Project::MyForm::BTNAuthorization_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ login = Authorization_Login->Text->Trim();
	String^ password = Authorization_Password->Text->Trim();

	if (String::IsNullOrWhiteSpace(login) || String::IsNullOrWhiteSpace(password) || (login == "Логин" && password == "Пароль")) {
		MessageBox::Show("Введите логин и пароль.", "Ошибка авторизации", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	try {
		String^ query = "SELECT [ID] FROM Login WHERE [Name_Users] = @Login AND [Password_Users] = @Password";
		SqlCommand^ cmd = gcnew SqlCommand(query, DBconnection);
		cmd->Parameters->AddWithValue("@Login", login);
		cmd->Parameters->AddWithValue("@Password", password);
		Object^ result = cmd->ExecuteScalar();
		if (result != nullptr && result != DBNull::Value) {
			currentUserId = safe_cast<int>(result);
			Authorization->Visible = false;
			pictureBox2->Visible = false;
			MyForm_Load(this, gcnew System::EventArgs());
		}
		else {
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
		String^ insertQuery = "INSERT INTO Login ([Name_Users], [Password_Users]) VALUES (@Name_Users, @Password_Users)";
		SqlCommand^ insertCmd = gcnew SqlCommand(insertQuery, DBconnection);
		insertCmd->Parameters->AddWithValue("@Name_Users", login);
		insertCmd->Parameters->AddWithValue("@Password_Users", password);

		int rowsAffected = insertCmd->ExecuteNonQuery();
		if (rowsAffected > 0) {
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
}
System::Void Project::MyForm::BTN_Buy_Click(System::Object^ sender, System::EventArgs^ e) {
	System::Diagnostics::Process::Start("https://vk.com/");
}