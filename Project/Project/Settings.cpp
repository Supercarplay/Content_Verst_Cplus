#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;
//
//	Подгрузка настроек
//
System::Void Project::MyForm::LoadSettings() {
	if (Settings == false) {
		if (!currentUserId.HasValue) {
			ID_Group_text->Text = "Введите ID телеграм-канала";
			return;
		}
		try {
			String^ queryID = "SELECT [ID_Group], [Telegram_ID] FROM Login WHERE [ID] = @ID";
			SqlCommand^ cmd = gcnew SqlCommand(queryID, DBconnection);
			cmd->Parameters->AddWithValue("@ID", currentUserId.Value);
			SqlDataReader^ reader = cmd->ExecuteReader();

			if (reader->Read()) {
				// Обработка ID_Group
				if (reader["ID_Group"] != DBNull::Value) {
					ID_Group_text->Text = reader["ID_Group"]->ToString();
				}
				else {
					ID_Group_text->Text = "";
				}

				// Обработка Telegram_ID
				if (reader["Telegram_ID"] == DBNull::Value) {
					currentTelegramID = Nullable<int>();
				}
				else {
					currentTelegramID = safe_cast<int>(reader["Telegram_ID"]);
				}

				if (currentTelegramID.HasValue) {
					Text_LinkTG->Text = "Аккаунт привязан";
				}
				else {
					Text_LinkTG->Text = "Аккаунт не привязан";
				}
			}
			else {
				// Пользователь не найден
				ID_Group_text->Text = "";
				currentTelegramID = Nullable<int>();
				Text_LinkTG->Text = "Аккаунт не найден";
			}
			reader->Close();

			String^ Settingsquery = "SELECT [Visible_Data], [Visible_Name], [Visible_About], [Visible_Text], [Visible_Scences],"
				"[Visible_Media], [has_Approved], [End_Word] "
				"FROM UserSettings WHERE [ID_Users] = @ID";
			SqlCommand^ Settingscmd = gcnew SqlCommand(Settingsquery, DBconnection);
			Settingscmd->Parameters->AddWithValue("@ID", currentUserId.Value);

			SqlDataReader^ readerSettings = Settingscmd->ExecuteReader();
			if (readerSettings->Read()) {
				//Основная таблица
				Date_post->Visible = Convert::ToBoolean(readerSettings["Visible_Data"]);
				name_post->Visible = Convert::ToBoolean(readerSettings["Visible_Name"]);
				About_post->Visible = Convert::ToBoolean(readerSettings["Visible_About"]);
				Text_post->Visible = Convert::ToBoolean(readerSettings["Visible_Text"]);
				Scencens_post->Visible = Convert::ToBoolean(readerSettings["Visible_Scences"]);
				ViewMedia_post->Visible = Convert::ToBoolean(readerSettings["Visible_Media"]);

				//Архив таблица
				Archive_Data->Visible = Convert::ToBoolean(readerSettings["Visible_Data"]);
				Archive_Name->Visible = Convert::ToBoolean(readerSettings["Visible_Name"]);
				Archive_About->Visible = Convert::ToBoolean(readerSettings["Visible_About"]);
				Archive_Text->Visible = Convert::ToBoolean(readerSettings["Visible_Text"]);
				Archive_Scencens->Visible = Convert::ToBoolean(readerSettings["Visible_Scences"]);
				Archive_ViewMedia->Visible = Convert::ToBoolean(readerSettings["Visible_Media"]);

				//Согласование постов
				CheckApproved->Visible = Convert::ToBoolean(readerSettings["has_Approved"]);
				checkApprovedEdit->Visible = Convert::ToBoolean(readerSettings["has_Approved"]);

				//Отображение в настройках
				CheckVisibleColums->SetItemChecked(0, Convert::ToBoolean(readerSettings["Visible_Data"]));
				CheckVisibleColums->SetItemChecked(1, Convert::ToBoolean(readerSettings["Visible_Name"]));
				CheckVisibleColums->SetItemChecked(2, Convert::ToBoolean(readerSettings["Visible_About"]));
				CheckVisibleColums->SetItemChecked(3, Convert::ToBoolean(readerSettings["Visible_Text"]));
				CheckVisibleColums->SetItemChecked(4, Convert::ToBoolean(readerSettings["Visible_Scences"]));
				CheckVisibleColums->SetItemChecked(5, Convert::ToBoolean(readerSettings["Visible_Media"]));

				checkedApproved->SetItemChecked(0, Convert::ToBoolean(readerSettings["has_Approved"]));

				if (readerSettings["End_Word"] == DBNull::Value) {
					repeatWord->Text = "";
				}
				else {
					repeatWord->Text = safe_cast<String^>(readerSettings["End_Word"]);
				}
			}
			else {
				Date_post->Visible = true;
				name_post->Visible = true;
				About_post->Visible = true;
				Text_post->Visible = true;
				Scencens_post->Visible = true;
				ViewMedia_post->Visible = true;

				Archive_Data->Visible = true;
				Archive_Name->Visible = true;
				Archive_About->Visible = true;
				Archive_Text->Visible = true;
				Archive_Scencens->Visible = true;
				Archive_ViewMedia->Visible = true;
			}
			readerSettings->Close();
		}
		catch (Exception^ ex) {
			MessageBox::Show("Ошибка загрузки настроек:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			ID_Group_text->Text = "";
		}
	}
}

//
//	Настройка бота для публикаций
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
//	Сохранение настроек
//
System::Void Project::MyForm::BtnSaveSettings_Click(System::Object^ sender, System::EventArgs^ e) {
	if (!currentUserId.HasValue) {
		MessageBox::Show("Вы не авторизованы.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}

	try {
		String^ endWord = repeatWord->Text->Trim();
		String^ newGroupID = ID_Group_text->Text->Trim();
		String^ updateQuery = "UPDATE Login SET [ID_Group] = @ID_Group WHERE [ID] = @ID";
		SqlCommand^ cmd = gcnew SqlCommand(updateQuery, DBconnection);
		cmd->Parameters->AddWithValue("@ID_Group", newGroupID == "Введите ID телеграм-канала" ? DBNull::Value : safe_cast<Object^>(newGroupID));
		cmd->Parameters->AddWithValue("@ID", currentUserId.Value);
		cmd->ExecuteNonQuery();

		String^ checkQuery = "SELECT COUNT(*) FROM UserSettings WHERE [ID_Users] = @UserID";
		SqlCommand^ checkCmd = gcnew SqlCommand(checkQuery, DBconnection);
		checkCmd->Parameters->AddWithValue("@UserID", currentUserId.Value);
		int count = safe_cast<int>(checkCmd->ExecuteScalar());

		String^ SettingsQuery;
		if (count > 0) {
			//	Обновляем существующую запись
			SettingsQuery = "UPDATE UserSettings SET "
							"[Visible_Data] = @Visible_Data, "
							"[Visible_Name] = @Visible_Name, "
							"[Visible_About] = @Visible_About, "
							"[Visible_Text] = @Visible_Text, "
							"[Visible_Scences] = @Visible_Scences, "
							"[Visible_Media] = @Visible_Media, "
							"[has_Approved] = @has_Approved, "
							"[End_Word] = @End_Word "
							"WHERE [ID_Users] = @UserID";
		}
		else {
			//	Создаём новую запись
			SettingsQuery = "INSERT INTO UserSettings ("
							"[ID_Users], [Visible_Data], [Visible_Name], [Visible_About], "
							"[Visible_Text], [Visible_Scences], [Visible_Media], [has_Approved], [End_Word]) "
							"VALUES (@UserID, @Visible_Data, @Visible_Name, @Visible_About, "
							"@Visible_Text, @Visible_Scences, @Visible_Media, @has_Approved, @End_Word)";
		}

		SqlCommand^ SettingsCmd = gcnew SqlCommand(SettingsQuery, DBconnection);
		SettingsCmd->Parameters->AddWithValue("@UserID", currentUserId.Value);
		SettingsCmd->Parameters->AddWithValue("@Visible_Data", CheckVisibleColums->GetItemChecked(0));
		SettingsCmd->Parameters->AddWithValue("@Visible_Name", CheckVisibleColums->GetItemChecked(1));
		SettingsCmd->Parameters->AddWithValue("@Visible_About", CheckVisibleColums->GetItemChecked(2));
		SettingsCmd->Parameters->AddWithValue("@Visible_Text", CheckVisibleColums->GetItemChecked(3));
		SettingsCmd->Parameters->AddWithValue("@Visible_Scences", CheckVisibleColums->GetItemChecked(4));
		SettingsCmd->Parameters->AddWithValue("@Visible_Media", CheckVisibleColums->GetItemChecked(5));
		SettingsCmd->Parameters->AddWithValue("@has_Approved", checkedApproved->GetItemChecked(0));
		SettingsCmd->Parameters->AddWithValue("@End_Word", endWord == "Введите постоянную конечную фразу" ? DBNull::Value : safe_cast<Object^>(endWord));
		SettingsCmd->ExecuteNonQuery();

		//	Применение настроек видимости столбцов
		Date_post->Visible = CheckVisibleColums->GetItemChecked(0);
		name_post->Visible = CheckVisibleColums->GetItemChecked(1);
		About_post->Visible = CheckVisibleColums->GetItemChecked(2);
		Text_post->Visible = CheckVisibleColums->GetItemChecked(3);
		Scencens_post->Visible = CheckVisibleColums->GetItemChecked(4);
		ViewMedia_post->Visible = CheckVisibleColums->GetItemChecked(5);

		Archive_Data->Visible = CheckVisibleColums->GetItemChecked(0);
		Archive_Name->Visible = CheckVisibleColums->GetItemChecked(1);
		Archive_About->Visible = CheckVisibleColums->GetItemChecked(2);
		Archive_Text->Visible = CheckVisibleColums->GetItemChecked(3);
		Archive_Scencens->Visible = CheckVisibleColums->GetItemChecked(4);
		Archive_ViewMedia->Visible = CheckVisibleColums->GetItemChecked(5);


		SettingsGroup->Visible = false;
		Table_post->Enabled = true;
		Archive_Table->Enabled = true;
		button_New_post->Enabled = true;
		Settings = false;

		MessageBox::Show("Настройки успешно сохранены.", "Успех", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка сохранения настроек:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
}
System::Void Project::MyForm::Add_bot_settings_Click(System::Object^ sender, System::EventArgs^ e) {
	System::Diagnostics::Process::Start("https://t.me/Content_Verst_Bot");
}

System::Void Project::MyForm::BtnLinkTG_Click(System::Object^ sender, System::EventArgs^ e) {
	System::Diagnostics::Process::Start("https://t.me/Content_Verst_Bot?start=bind_"+currentUserId);
}

//
//	Работа CheckedListBox
//
System::Void Project::MyForm::CheckVisibleColums_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
	int index = CheckVisibleColums->IndexFromPoint(e->Location);
	if (index != -1) {
		bool current = CheckVisibleColums->GetItemChecked(index);
		CheckVisibleColums->SetItemChecked(index, !current);
	}
}
System::Void Project::MyForm::checkedApproved_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
	int index = checkedApproved->IndexFromPoint(e->Location);
	if (index != -1) {
		bool current = checkedApproved->GetItemChecked(index);
		checkedApproved->SetItemChecked(index, !current);
	}
}