#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;
//
// Синхронизация стилей таблиц
//
System::Void Project::MyForm::CopyStyleToArchiveTable() {
	Archive_Table->BackgroundColor = Table_post->BackgroundColor;
	Archive_Table->BorderStyle = Table_post->BorderStyle;
	Archive_Table->GridColor = Table_post->GridColor;
	Archive_Table->CellBorderStyle = Table_post->CellBorderStyle;
	Archive_Table->RowHeadersVisible = Table_post->RowHeadersVisible;
	Archive_Table->ReadOnly = Table_post->ReadOnly;
	Archive_Table->AllowUserToAddRows = Table_post->AllowUserToAddRows;
	Archive_Table->AllowUserToDeleteRows = Table_post->AllowUserToDeleteRows;

	Archive_Table->ColumnHeadersDefaultCellStyle = Table_post->ColumnHeadersDefaultCellStyle;
	Archive_Table->DefaultCellStyle = Table_post->DefaultCellStyle;
	Archive_Table->RowsDefaultCellStyle = Table_post->RowsDefaultCellStyle;

	Archive_Table->BackColor = Table_post->BackColor;
	Archive_Table->ForeColor = Table_post->ForeColor;
}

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
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files], [Approved] "
			"FROM TablePost WHERE [Published] = 0 ORDER BY [Date_post]";
		command = gcnew SqlCommand(query, DBconnection);
	}
	else {
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files], [Approved] "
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
	IsAprroved->DataPropertyName = "Approved";

	Table_post->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
	Table_post->DefaultCellStyle->WrapMode = DataGridViewTriState::True;
	Table_post->AutoSizeRowsMode = DataGridViewAutoSizeRowsMode::AllCells;
	for each(DataGridViewColumn ^ col in Table_post->Columns) {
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
	Archive_Data->Width = 75;
	Archive_ViewMedia->AutoSizeMode = DataGridViewAutoSizeColumnMode::None;
	Archive_ViewMedia->Width = 60;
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
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files], [Approved] "
			"FROM TablePost WHERE [Published] = 1 ORDER BY [Date_post]";
		command = gcnew SqlCommand(query, DBconnection);
	}
	else {
		query = "SELECT [ID], [Date_post], [name_post], [About_post], [Text_post], [Scencens_post], [ViewMedia_post], [Files], [Approved] "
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
	Archive_IsAprroved->DataPropertyName = "Aprroved";

	Archive_Table->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
	Archive_Table->DefaultCellStyle->WrapMode = DataGridViewTriState::True;
	Archive_Table->AutoSizeRowsMode = DataGridViewAutoSizeRowsMode::AllCells;
	for each(DataGridViewColumn ^ col in Archive_Table->Columns) {
		col->SortMode = DataGridViewColumnSortMode::NotSortable;
	}
	//Возвращение на место прокрутки после обновление таблицы
	if (savedScrollIndex >= 0 && savedScrollIndex < Archive_Table->Rows->Count) {
		Archive_Table->FirstDisplayedScrollingRowIndex = savedScrollIndex;
	}
}

//
// Структура взаимодействия с кнопками удаление и редактирования и просмотр файла
//
System::Void Project::MyForm::Table_post_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
	if (e->RowIndex < 0) return;

	int editColIndex = Table_post->Columns["EditButton"]->Index;
	int deleteColIndex = Table_post->Columns["DeleteButton"]->Index;

	if (e->ColumnIndex == Table_post->Columns["ViewMedia_post"]->Index) {
		DataGridViewRow^ row = Table_post->Rows[e->RowIndex];
		Object^ fileObj = row->Cells["Files_post"]->Value;
		Object^ dateObj = row->Cells["Date_post"]->Value;
		String^ DopName;
		if (dateObj != nullptr && dateObj != DBNull::Value) {
			DateTime postDate = safe_cast<DateTime>(dateObj);
			DopName = postDate.ToString("yyyyMMdd");
		}
		if (fileObj != nullptr && fileObj != DBNull::Value) {
			String^ relativePath = safe_cast<String^>(fileObj);
			String^ filePostDir = System::IO::Path::Combine(Application::StartupPath, "FilePost");
			String^ fullPath = System::IO::Path::Combine(filePostDir, relativePath);

			if (System::IO::File::Exists(fullPath)) {
				try {
					System::Diagnostics::Process::Start(fullPath);
				}
				catch (Exception^ ex) {
					MessageBox::Show("Выполняется синхронизация, ожидайте", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
					SyncDirectories(localDir, serverDir);
				}
			}
			else {
				MessageBox::Show("Выполняется синхронизация, ожидайте", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
				SyncDirectories(localDir, serverDir);
			}
		}
		else {
			MessageBox::Show("К этому посту не прикреплён файл.", "Информация", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
		return;
	}
	if (e->ColumnIndex == editColIndex) {

		ReturnArchive->Visible = false;
		DataGridViewRow^ row = Table_post->Rows[e->RowIndex];
		Object^ idObj = row->Cells["ID"]->Value;
		if (idObj == nullptr || idObj == DBNull::Value) {
			MessageBox::Show("Не удалось загрузить ID записи.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		currentEditPostID = Convert::ToInt32(idObj);

		Object^ dateObj = row->Cells["Date_post"]->Value;
		Object^ nameObj = row->Cells["name_post"]->Value;
		Object^ aboutObj = row->Cells["About_post"]->Value;
		Object^ textObj = row->Cells["Text_post"]->Value;
		Object^ scencensObj = row->Cells["Scencens_post"]->Value;
		Object^ mediaObj = row->Cells["ViewMedia_post"]->Value;
		Object^ FileObj = row->Cells["Files_post"]->Value;
		Object^ approvedObj = row->Cells["IsAprroved"]->Value;
		HistoryFileEditPost = Convert::ToString(FileObj);

		if (dateObj != nullptr && dateObj != DBNull::Value) {
			DateTime postDateTime = safe_cast<DateTime>(dateObj);
			dateTimePicker_Editpost->Value = postDateTime.Date;
			TimePicker_Editpost->Value = DateTime::Today + postDateTime.TimeOfDay;
		}

		Name_Edit_post->Text = (nameObj != nullptr && nameObj != DBNull::Value) ? safe_cast<String^>(nameObj) : "";
		About_Edit_post->Text = (aboutObj != nullptr && aboutObj != DBNull::Value) ? safe_cast<String^>(aboutObj) : "";
		text_Edit_post->Text = (textObj != nullptr && textObj != DBNull::Value) ? safe_cast<String^>(textObj) : "";
		Continuity_Edit_post->Text = (scencensObj != nullptr && scencensObj != DBNull::Value) ? safe_cast<String^>(scencensObj) : "";
		linkEditFile->Text = (FileObj != nullptr && FileObj != DBNull::Value) ? safe_cast<String^>(FileObj) : "";

		View_media_Edit->SelectedIndex = 0;
		if (mediaObj != nullptr && mediaObj != DBNull::Value) {
			String^ mediaStr = safe_cast<String^>(mediaObj);
			for (int i = 0; i < View_media_Edit->Items->Count; i++) {
				if (View_media_Edit->Items[i]->ToString() == mediaStr) {
					View_media_Edit->SelectedIndex = i;
					break;
				}
			}
		}
		if (FileObj != nullptr && FileObj != DBNull::Value) {
			String^ fileName = safe_cast<String^>(FileObj);
			linkEditFile->Text = fileName;
			linkEditFile->Visible = true;
			selectedFileForEditPost = fileName;
			HistoryFileEditPost = selectedFileForEditPost;
			DeleteEditFiles->Visible = true;
			DeleteEditFiles->Enabled = true;
		}
		else {
			linkEditFile->Text = "";
			linkEditFile->Visible = false;
			selectedFileForEditPost = nullptr;
			DeleteEditFiles->Visible = false;
			DeleteEditFiles->Enabled = false;
		}

		
		if (approvedObj != nullptr && approvedObj != DBNull::Value) {
			bool isApproved = Convert::ToBoolean(approvedObj);
			checkApprovedEdit->SetItemChecked(0, isApproved);
		}
		

		if (Edit_post->Visible == false) {
			Edit_post->Visible = true;
			Table_post->Enabled = false;
			BtnArchive->Enabled = false;
			Btnsettings->Enabled = false;
			button_New_post->Enabled = false;
		}
	}
	else if (e->ColumnIndex == deleteColIndex) {
		String^ postName = safe_cast<String^>(Table_post->Rows[e->RowIndex]->Cells["name_post"]->Value);
		System::Windows::Forms::DialogResult res = MessageBox::Show(
			"Удалить пост \"" + postName + "\"?",
			"Подтверждение",
			MessageBoxButtons::YesNo,
			MessageBoxIcon::Question
		);
		if (res == System::Windows::Forms::DialogResult::Yes) {
			try {
				String^ fileNameDelete = Convert::ToString(Table_post->Rows[e->RowIndex]->Cells["Files_post"]->Value);
				String^ destServer = System::IO::Path::Combine(serverDir, fileNameDelete);
				String^ deleteQuery = "DELETE FROM TablePost WHERE [ID] = @ID";
				SqlCommand^ cmd = gcnew SqlCommand(deleteQuery, DBconnection);
				int idToDelete = Convert::ToInt32(Table_post->Rows[e->RowIndex]->Cells["ID"]->Value);
				cmd->Parameters->AddWithValue("@ID", idToDelete);
				if (System::IO::File::Exists(destServer)) {
					System::IO::File::Delete(destServer);
				}
				cmd->ExecuteNonQuery();
				MyForm_Load(this, gcnew System::EventArgs());
			}
			catch (Exception^ ex) {
				MessageBox::Show("Ошибка удаления:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	}
}
//
// Структура взаимодействия с кнопками восстановления и просмотр файла в архиве
//
System::Void Project::MyForm::Archive_Table_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
	if (e->RowIndex < 0) return;
	int returnColIndex = Archive_Table->Columns["BtnReturn"]->Index;

	if (e->ColumnIndex == Archive_Table->Columns["Archive_ViewMedia"]->Index) {
		DataGridViewRow^ row = Archive_Table->Rows[e->RowIndex];
		Object^ fileObj = row->Cells["Archive_post"]->Value;
		Object^ dateObj = row->Cells["Archive_Data"]->Value;
		String^ DopName;
		if (dateObj != nullptr && dateObj != DBNull::Value) {
			DateTime postDate = safe_cast<DateTime>(dateObj);
			DopName = postDate.ToString("yyyyMMdd");
		}
		if (fileObj != nullptr && fileObj != DBNull::Value) {
			String^ relativePath = safe_cast<String^>(fileObj);
			String^ filePostDir = System::IO::Path::Combine(Application::StartupPath, "FilePost");
			String^ fullPath = System::IO::Path::Combine(filePostDir, relativePath);
			if (System::IO::File::Exists(fullPath)) {
				try {
					System::Diagnostics::Process::Start(fullPath);
				}
				catch (Exception^ ex) {
					MessageBox::Show("Выполняется синхронизация, ожидайте", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
					SyncDirectories(localDir, serverDir);
				}
			}
			else {
				MessageBox::Show("Выполняется синхронизация, ожидайте", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
				SyncDirectories(localDir, serverDir);
			}
		}
		else {
			MessageBox::Show("К этому посту не прикреплён файл.", "Информация", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
		return;
	}

	if (e->ColumnIndex == returnColIndex) {
		DataGridViewRow^ row = Archive_Table->Rows[e->RowIndex];
		Object^ idObj = row->Cells["Archive_ID"]->Value;
		if (idObj == nullptr || idObj == DBNull::Value) {
			MessageBox::Show("Не удалось загрузить ID записи.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		currentEditPostID = Convert::ToInt32(idObj);
		isEditingFromArchive = true;
		ReturnArchive->Visible = true;

		Object^ dateObj = row->Cells["Archive_Data"]->Value;
		Object^ nameObj = row->Cells["Archive_Name"]->Value;
		Object^ aboutObj = row->Cells["Archive_About"]->Value;
		Object^ textObj = row->Cells["Archive_Text"]->Value;
		Object^ scencensObj = row->Cells["Archive_Scencens"]->Value;
		Object^ mediaObj = row->Cells["Archive_ViewMedia"]->Value;
		Object^ fileObj = row->Cells["Archive_post"]->Value;
		Object^ approvedObj = row->Cells["Archive_IsAprroved"]->Value;

		if (dateObj != nullptr && dateObj != DBNull::Value) {
			DateTime postDateTime = safe_cast<DateTime>(dateObj);
			dateTimePicker_Editpost->Value = postDateTime.Date;
			TimePicker_Editpost->Value = DateTime::Today + postDateTime.TimeOfDay;
		}
		Name_Edit_post->Text = (nameObj != nullptr && nameObj != DBNull::Value) ? safe_cast<String^>(nameObj) : "";
		About_Edit_post->Text = (aboutObj != nullptr && aboutObj != DBNull::Value) ? safe_cast<String^>(aboutObj) : "";
		text_Edit_post->Text = (textObj != nullptr && textObj != DBNull::Value) ? safe_cast<String^>(textObj) : "";
		Continuity_Edit_post->Text = (scencensObj != nullptr && scencensObj != DBNull::Value) ? safe_cast<String^>(scencensObj) : "";
		linkEditFile->Text = (fileObj != nullptr && fileObj != DBNull::Value) ? safe_cast<String^>(fileObj) : "";

		View_media_Edit->SelectedIndex = 0;
		if (mediaObj != nullptr && mediaObj != DBNull::Value) {
			String^ mediaStr = safe_cast<String^>(mediaObj);
			for (int i = 0; i < View_media_Edit->Items->Count; i++) {
				if (View_media_Edit->Items[i]->ToString() == mediaStr) {
					View_media_Edit->SelectedIndex = i;
					break;
				}
			}
		}

		if (fileObj != nullptr && fileObj != DBNull::Value) {
			String^ fileName = safe_cast<String^>(fileObj);
			linkEditFile->Text = fileName;
			linkEditFile->Visible = true;
			selectedFileForEditPost = fileName;
			HistoryFileEditPost = selectedFileForEditPost;
			DeleteEditFiles->Visible = true;
			DeleteEditFiles->Enabled = true;
		}
		else {
			linkEditFile->Visible = false;
			selectedFileForEditPost = nullptr;
			DeleteEditFiles->Visible = false;
			DeleteEditFiles->Enabled = false;
		}
				
		if (approvedObj != nullptr && approvedObj != DBNull::Value) {
			bool isApproved = Convert::ToBoolean(approvedObj);
			checkApprovedEdit->SetItemChecked(0, isApproved);
		}
		

		Edit_post->Visible = true;
		Table_post->Enabled = false;
		Archive_Table->Enabled = false;
		BtnArchive->Enabled = false;
		Btnsettings->Enabled = false;
	}
}