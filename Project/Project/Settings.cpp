#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

//
//	Настройка бота для публикаций
//
System::Void Project::MyForm::Btnsettings_Click(System::Object^ sender, System::EventArgs^ e) {
	if (SettingsGroup->Visible == false) {
		SettingsGroup->Visible = true;
		Table_post->Enabled = false;
		Archive_Table->Enabled = false;
		button_New_post->Enabled = false;
		LoadGroupID();
	}
	else {
		SettingsGroup->Visible = false;
		Table_post->Enabled = true;
		Archive_Table->Enabled = true;
		button_New_post->Enabled = true;
	}
}
System::Void Project::MyForm::BtnSaveSettings_Click(System::Object^ sender, System::EventArgs^ e) {
	if (!currentUserId.HasValue) {
		MessageBox::Show("Вы не авторизованы.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}
	try {
		String^ newGroupID = ID_Group_text->Text->Trim();
		String^ updateQuery = "UPDATE Login SET [ID_Group] = @ID_Group WHERE [ID] = @ID";
		SqlCommand^ cmd = gcnew SqlCommand(updateQuery, DBconnection);
		cmd->Parameters->AddWithValue("@ID_Group", newGroupID == "" ? DBNull::Value : safe_cast<Object^>(newGroupID));
		cmd->Parameters->AddWithValue("@ID", currentUserId.Value);
		int rowsAffected = cmd->ExecuteNonQuery();
		if (rowsAffected <= 0) {
			MessageBox::Show("Не удалось обновить настройки.", "Предупреждение", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
		SettingsGroup->Visible = false;
		Table_post->Enabled = true;
		Archive_Table->Enabled = true;
		button_New_post->Enabled = true;
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка сохранения настроек:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
}
System::Void Project::MyForm::Add_bot_settings_Click(System::Object^ sender, System::EventArgs^ e) {
	System::Diagnostics::Process::Start("https://t.me/");
}