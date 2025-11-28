#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;

//
//Функционал приложения при загрузке и закрытие
//
System::Void Project::MyForm::MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
	Table_post->AutoGenerateColumns = false;
	Date_post->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	Date_post->Width = 75;
	ViewMedia_post->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	ViewMedia_post->Width = 60;

	EditButton->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	EditButton->Width = 50;
	EditButton->UseColumnTextForButtonValue = true;
	EditButton->Text = L"✎";

	DeleteButton->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	DeleteButton->Width = 50;
	DeleteButton->UseColumnTextForButtonValue = true;
	DeleteButton->Text = L"✕";

	//Сохранения места прокрутки при обновление таблицы
	int savedScrollIndex = -1;
	if (Table_post->Rows->Count > 0) {
		savedScrollIndex = Table_post->FirstDisplayedScrollingRowIndex;
	}

	String^ query;
	SqlCommand^ command;
	if (IsAdminUser()) {
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files] "
			"FROM TablePost WHERE [Published] = 0 ORDER BY [Date_post]";
		command = gcnew SqlCommand(query, DBconnection);
	}
	else {
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files] "
			"FROM TablePost WHERE [Published] = 0 AND [Users_ID] = @UserID ORDER BY [Date_post]";
		command = gcnew SqlCommand(query, DBconnection);
		if (currentUserId.HasValue) {
			command->Parameters->AddWithValue("@UserID", currentUserId.Value);
		}
		else {
			command->Parameters->AddWithValue("@UserID", DBNull::Value);
		}
	}
	SqlDataAdapter^ adapter = gcnew SqlDataAdapter(command);
	DataTable^ dataTable = gcnew DataTable();

	adapter->Fill(dataTable);

	Table_post->DataSource = dataTable;
	ID->DataPropertyName = "ID";
	Date_post->DataPropertyName = "Date_post";
	name_post->DataPropertyName = "name_post";
	About_post->DataPropertyName = "About_post";
	Text_post->DataPropertyName = "Text_post";
	Scencens_post->DataPropertyName = "Scencens_post";
	ViewMedia_post->DataPropertyName = "ViewMedia_post";
	Files_post->DataPropertyName = "Files";
	Table_post->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
	Table_post->DefaultCellStyle->WrapMode = DataGridViewTriState::True;
	Table_post->AutoSizeRowsMode = DataGridViewAutoSizeRowsMode::AllCells;
	for each (DataGridViewColumn ^ col in Table_post->Columns) {
		col->SortMode = DataGridViewColumnSortMode::NotSortable;
	}
	//Возвращение на место прокрутки после обновление таблицы
	if (savedScrollIndex >= 0 && savedScrollIndex < Table_post->Rows->Count) {
		Table_post->FirstDisplayedScrollingRowIndex = savedScrollIndex;
	}

	LoadArchiveData();
}
System::Void Project::MyForm::LoadArchiveData() {
	Archive_Table->AutoGenerateColumns = false;
	Archive_Data->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	Archive_Data->Width = 100;
	Archive_ViewMedia->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	Archive_ViewMedia->Width = 100;
	BtnReturn->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	BtnReturn->Width = 50;
	BtnReturn->UseColumnTextForButtonValue = true;
	BtnReturn->Text = L"↩";

	//Сохранения места прокрутки при обновление таблицы
	int savedScrollIndex = -1;
	if (Archive_Table->Rows->Count > 0) {
		savedScrollIndex = Archive_Table->FirstDisplayedScrollingRowIndex;
	}

	String^ query;
	SqlCommand^ command;
	if (IsAdminUser()) {
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files] "
			"FROM TablePost WHERE [Published] = 1 ORDER BY [Date_post]";
		command = gcnew SqlCommand(query, DBconnection);
	}
	else {
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files] "
			"FROM TablePost WHERE [Published] = 1 AND [Users_ID] = @UserID ORDER BY [Date_post]";
		command = gcnew SqlCommand(query, DBconnection);
		if (currentUserId.HasValue) {
			command->Parameters->AddWithValue("@UserID", currentUserId.Value);
		}
		else {
			command->Parameters->AddWithValue("@UserID", DBNull::Value);
		}
	}
	SqlDataAdapter^ adapter = gcnew SqlDataAdapter(command);
	DataTable^ dataTable = gcnew DataTable();
	adapter->Fill(dataTable);
	Archive_Table->DataSource = dataTable;

	Archive_ID->DataPropertyName = "ID";
	Archive_Data->DataPropertyName = "Date_post";
	Archive_Name->DataPropertyName = "name_post";
	Archive_About->DataPropertyName = "About_post";
	Archive_Text->DataPropertyName = "Text_post";
	Archive_Scencens->DataPropertyName = "Scencens_post";
	Archive_ViewMedia->DataPropertyName = "ViewMedia_post";
	Archive_post->DataPropertyName = "Files";

	Archive_Table->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
	Archive_Table->DefaultCellStyle->WrapMode = DataGridViewTriState::True;
	Archive_Table->AutoSizeRowsMode = DataGridViewAutoSizeRowsMode::AllCells;
	for each (DataGridViewColumn ^ col in Archive_Table->Columns) {
		col->SortMode = DataGridViewColumnSortMode::NotSortable;
	}
	//Возвращение на место прокрутки после обновление таблицы
	if (savedScrollIndex >= 0 && savedScrollIndex < Archive_Table->Rows->Count) {
		Archive_Table->FirstDisplayedScrollingRowIndex = savedScrollIndex;
	}
}

System::Void Project::MyForm::LoadGroupID() {
	if (!currentUserId.HasValue) {
		ID_Group_text->Text = "";
		return;
	}
	try {
		String^ query = "SELECT [ID_Group] FROM Login WHERE [ID] = @ID";
		SqlCommand^ cmd = gcnew SqlCommand(query, DBconnection);
		cmd->Parameters->AddWithValue("@ID", currentUserId.Value);
		Object^ result = cmd->ExecuteScalar();
		if (result != nullptr && result != DBNull::Value) {
			ID_Group_text->Text = safe_cast<String^>(result);
		}
		else {
			ID_Group_text->Text = "";
		}
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка загрузки настроек:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
		ID_Group_text->Text = "";
	}
}
System::Void Project::MyForm::MyForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
	try {
		if (DBconnection != nullptr && DBconnection->State == ConnectionState::Open) {
			DBconnection->Close();
		}
	}
	catch (Exception^) {}
}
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
// Структура создания новых постов
//
System::Void Project::MyForm::button1_Click(System::Object^ sender, System::EventArgs^ e) {
	if (Panel_New_post->Visible == false) {
		Panel_New_post->Visible = true;
		button_New_post->Text = L"Закрыть окно";
		Table_post->Enabled = false;
		BtnArchive->Enabled = false;
		Btnsettings->Enabled = false;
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
	}
}

System::Void Project::MyForm::Save_button_Click(System::Object^ sender, System::EventArgs^ e) {
	try {
		String^ insertQuery = "INSERT INTO TablePost ([Users_ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files]) "
			"VALUES (@Users_ID, @Date_post, @name_post, @About_post, @Text_post, @Scencens_post, @ViewMedia_post, @Files)";

		SqlCommand^ cmd = gcnew SqlCommand(insertQuery, DBconnection);
		if (currentUserId.HasValue) {
			cmd->Parameters->AddWithValue("@Users_ID", currentUserId.Value);
		}
		else {
			cmd->Parameters->AddWithValue("@Users_ID", DBNull::Value);
		}
		DateTime selectedDate = Swith_date_new_post->Value;
		DateTime selectedTime = TimePicker_new_post->Value;
		//	Файловая система
		try {
			String^ DopName = selectedDate.ToString("yyyyMMdd");
			String^ filePostDir = System::IO::Path::Combine(Application::StartupPath, "FilePost");
			String^ dest = System::IO::Path::Combine(filePostDir, DopName + "_" + fileName);
			String^ destServer = System::IO::Path::Combine(serverDir, DopName + "_" + fileName);
			System::IO::File::Copy(src, dest, true);
			System::IO::File::Copy(src, destServer, true);
			selectedFileForNewPost = DopName + "_" + fileName;
		}
		catch (Exception^ ex) {

		}

		DateTime combinedDateTime = selectedDate.Date + selectedTime.TimeOfDay;
		cmd->Parameters->AddWithValue("@Date_post", combinedDateTime);
		cmd->Parameters->AddWithValue("@name_post", Textbox_Name_new_post->Text);
		Object^ aboutValue = String::IsNullOrWhiteSpace(Textbox_About_new_post->Text)
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(Textbox_About_new_post->Text);
		cmd->Parameters->AddWithValue("@About_post", aboutValue);

		Object^ textValue = String::IsNullOrWhiteSpace(textBox_Text_New_post->Text)
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(textBox_Text_New_post->Text);
		cmd->Parameters->AddWithValue("@Text_post", textValue);

		Object^ scencensValue = String::IsNullOrWhiteSpace(textBox_Continuity_new_post->Text)
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(textBox_Continuity_new_post->Text);
		cmd->Parameters->AddWithValue("@Scencens_post", scencensValue);

		Object^ mediaValue = String::IsNullOrWhiteSpace(Swith_view_media->Text) || Swith_view_media->SelectedIndex == 0
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(Swith_view_media->Text);
		cmd->Parameters->AddWithValue("@ViewMedia_post", mediaValue);

		Object^ filesValue = selectedFileForNewPost
			? safe_cast<Object^>(selectedFileForNewPost)
			: static_cast<Object^>(DBNull::Value);
		cmd->Parameters->AddWithValue("@Files", filesValue);

		int rowsAffected = cmd->ExecuteNonQuery();
		
		MyForm_Load(sender, e);

		Panel_New_post->Visible = false;
		button_New_post->Text = L"Добавить пост";

		Textbox_Name_new_post->Clear();
		Textbox_About_new_post->Clear();
		textBox_Text_New_post->Clear();
		textBox_Continuity_new_post->Clear();
		Swith_view_media->SelectedIndex = 0;
		DeleteFile->Visible = false;
		DeleteFile->Enabled = false;
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка сохранения:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
	src = nullptr;
	fileName = nullptr;
	selectedFileForNewPost = nullptr;
	linkFile->Visible = false;
	BtnAddFiles->Text = L"Добавить файл";
	Table_post->Enabled = true;
	BtnArchive->Enabled = true;
	Btnsettings->Enabled = true;
}
//
//	Редактирование постов
//
System::Void Project::MyForm::Save_editbutton_Click(System::Object^ sender, System::EventArgs^ e) {
	try {
		String^ updateQuery;
		if (isEditingFromArchive) {
			updateQuery = "UPDATE TablePost SET " +
				"[Date_post] = @Date_post, " +
				"[name_post] = @name_post, " +
				"[About_post] = @About_post, " +
				"[Text_post] = @Text_post, " +
				"[Scencens_post] = @Scencens_post, " +
				"[ViewMedia_post] = @ViewMedia_post, " +
				"[Files] = @Files, " +
				"[Published] = 0 " +
				"WHERE [ID] = @ID";
		}
		else {
			updateQuery = "UPDATE TablePost SET " +
				"[Date_post] = @Date_post, " +
				"[name_post] = @name_post, " +
				"[About_post] = @About_post, " +
				"[Text_post] = @Text_post, " +
				"[Scencens_post] = @Scencens_post, " +
				"[ViewMedia_post] = @ViewMedia_post, " +
				"[Files] = @Files " +
				"WHERE [ID] = @ID";
		}



		SqlCommand^ cmd = gcnew SqlCommand(updateQuery, DBconnection);
		DateTime selectedDate = dateTimePicker_Editpost->Value;
		DateTime selectedTime = TimePicker_Editpost->Value;
		//	Файловая система
		try {
			String^ DopName = selectedDate.ToString("yyyyMMdd");
			String^ filePostDir = System::IO::Path::Combine(Application::StartupPath, "FilePost");
			String^ dest = System::IO::Path::Combine(filePostDir, DopName + "_" + fileName);
			String^ destServer = System::IO::Path::Combine(serverDir, DopName + "_" + fileName);
			System::IO::File::Copy(src, dest, true);
			System::IO::File::Copy(src, destServer, true);
			selectedFileForEditPost = DopName + "_" + fileName;
			//	Попытка удалить старый файл
			try {
				String^ DeleteFile = System::IO::Path::Combine(filePostDir, HistoryFileEditPost);
				String^ DeleteFileServer = System::IO::Path::Combine(serverDir, HistoryFileEditPost);
				if (System::IO::File::Exists(DeleteFile) && System::IO::File::Exists(DeleteFileServer)) {
					System::IO::File::Delete(DeleteFile);
					System::IO::File::Delete(DeleteFileServer);
				}
			}
			catch (Exception^ ex) {}
		}
		catch (Exception^ ex) {}

		DateTime combinedDateTime = selectedDate.Date + selectedTime.TimeOfDay;
		cmd->Parameters->AddWithValue("@Date_post", combinedDateTime);
		cmd->Parameters->AddWithValue("@name_post", Name_Edit_post->Text);
		Object^ aboutValue = String::IsNullOrWhiteSpace(About_Edit_post->Text)
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(About_Edit_post->Text);
		cmd->Parameters->AddWithValue("@About_post", aboutValue);
		Object^ textValue = String::IsNullOrWhiteSpace(text_Edit_post->Text)
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(text_Edit_post->Text);
		cmd->Parameters->AddWithValue("@Text_post", textValue);
		Object^ scencensValue = String::IsNullOrWhiteSpace(Continuity_Edit_post->Text)
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(Continuity_Edit_post->Text);
		cmd->Parameters->AddWithValue("@Scencens_post", scencensValue);
		Object^ mediaValue = String::IsNullOrWhiteSpace(View_media_Edit->Text) || View_media_Edit->SelectedIndex == 0
			? static_cast<Object^>(DBNull::Value)
			: safe_cast<Object^>(View_media_Edit->Text);
		cmd->Parameters->AddWithValue("@ViewMedia_post", mediaValue);
		Object^ filesValue = selectedFileForEditPost
			? safe_cast<Object^>(selectedFileForEditPost)
			: static_cast<Object^>(DBNull::Value);
		cmd->Parameters->AddWithValue("@Files", filesValue);
		cmd->Parameters->AddWithValue("@ID", currentEditPostID);

		int rowsAffected = cmd->ExecuteNonQuery();
		if (rowsAffected <= 0) {
			MessageBox::Show("Не найден пост для обновления.", "Предупреждение", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
		
		isEditingFromArchive = false;
		ReturnArchive->Visible = false;
		MyForm_Load(this, gcnew System::EventArgs());
		Edit_post->Visible = false;
		currentEditPostID = 0;
		Table_post->Enabled = true;
		Archive_Table->Enabled = true;
		BtnArchive->Enabled = true;
		Btnsettings->Enabled = true;
		button_New_post->Enabled = true;
		DeleteEditFiles->Visible = false;
		DeleteEditFiles->Enabled = false;
	}
	catch (Exception^ ex) {
		MessageBox::Show("Ошибка обновления:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
	src = nullptr;
	fileName = nullptr;
	selectedFileForEditPost = nullptr;
	linkEditFile->Visible = false;
	BtnEditFile->Text = L"Добавить файл";
}

//
//	Добавление файлов
//
System::Void Project::MyForm::BtnAddFiles_Click(System::Object^ sender, System::EventArgs^ e) {

	if (openFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
		try {
			src = openFileDialog->FileName;
			fileName = System::IO::Path::GetFileName(src);
			linkFile->Text = fileName;
			linkFile->Visible = true;
			BtnAddFiles->Text = L"Изменить файл";
			DeleteFile->Visible = true;
			DeleteFile->Enabled = true;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Ошибка: " + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
}
System::Void Project::MyForm::BtnEditFile_Click(System::Object^ sender, System::EventArgs^ e) {
	if (openFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
		try {
			src = openFileDialog->FileName;
			fileName = System::IO::Path::GetFileName(src);
			linkEditFile->Text = fileName;
			linkEditFile->Visible = true;
			BtnAddFiles->Text = L"Изменить файл";
			DeleteFile->Visible = true;
			DeleteFile->Enabled = true;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Ошибка добавления файла: " + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
}

//
//	Удаление добавленного файла
//
System::Void Project::MyForm::DeleteFile_Click(System::Object^ sender, System::EventArgs^ e) {
	linkFile->Text = "Ссылка на файл";
	DeleteFile->Visible = false;
	DeleteFile->Enabled = false;
	src = nullptr;
	fileName = nullptr;
	selectedFileForNewPost = nullptr;
}
System::Void Project::MyForm::DeleteEditFiles_Click(System::Object^ sender, System::EventArgs^ e) {
		linkEditFile->Text = "Ссылка на файл";
		DeleteEditFiles->Visible = false;
		DeleteEditFiles->Enabled = false;
		src = nullptr;
		fileName = nullptr;
		selectedFileForEditPost = nullptr;
	}