#pragma endregion
#include "MyForm.h"
using namespace Project;
using namespace System;


System::Void Project::MyForm::SyncDirectories(String^ localDir, String^ serverDir) {
    try {
        // Убедимся, что папки существуют
        if (!System::IO::Directory::Exists(localDir)) {
            System::IO::Directory::CreateDirectory(localDir);
        }

        // получение имён файлов по ID
        String^ query = "SELECT [Files] FROM TablePost WHERE [Users_ID] = @UserID";
        SqlCommand^ cmd = gcnew SqlCommand(query, DBconnection);
        cmd->Parameters->AddWithValue("@UserID", currentUserId);

        SqlDataReader^ reader = nullptr;
        System::Collections::Generic::List<String^>^ allowedFiles = gcnew System::Collections::Generic::List<String^>();

        try {
            reader = cmd->ExecuteReader();
            while (reader->Read()) {
                String^ fileName = nullptr;
                if (!reader->IsDBNull(reader->GetOrdinal("Files"))) {
                    fileName = reader["Files"]->ToString();
                }
                if (!String::IsNullOrEmpty(fileName)) {
                    allowedFiles->Add(fileName);
                }
            }
        }
        finally {
            if (reader != nullptr && !reader->IsClosed) {
                reader->Close();
            }
        }

        // Получение список файлов
        array<String^>^ localFiles = System::IO::Directory::GetFiles(localDir);
        array<String^>^ serverFiles = System::IO::Directory::GetFiles(serverDir);

        // Фильтрация
        System::Collections::Generic::List<String^>^ filteredLocal = gcnew System::Collections::Generic::List<String^>();
        System::Collections::Generic::List<String^>^ filteredServer = gcnew System::Collections::Generic::List<String^>();

        for each(String ^ path in localFiles) {
            String^ name = System::IO::Path::GetFileName(path);
            if (allowedFiles->Contains(name)) {
                filteredLocal->Add(path);
            }
        }
        for each(String ^ path in serverFiles) {
            String^ name = System::IO::Path::GetFileName(path);
            if (allowedFiles->Contains(name)) {
                filteredServer->Add(path);
            }
        }

        auto localMap = gcnew System::Collections::Generic::Dictionary<String^, System::IO::FileInfo^>();
        auto serverMap = gcnew System::Collections::Generic::Dictionary<String^, System::IO::FileInfo^>();

        for each(String ^ path in filteredLocal) {
            System::IO::FileInfo^ fi = gcnew System::IO::FileInfo(path);
            localMap->Add(fi->Name, fi);
        }
        for each(String ^ path in filteredServer) {
            System::IO::FileInfo^ fi = gcnew System::IO::FileInfo(path);
            serverMap->Add(fi->Name, fi);
        }

        // Синхронизация
        for each(String ^ name in allowedFiles) {
            bool inLocal = localMap->ContainsKey(name);
            bool inServer = serverMap->ContainsKey(name);

            if (inLocal && inServer) {
                // Оба файла существуют — сравниваем даты
                if (localMap[name]->LastWriteTime < serverMap[name]->LastWriteTime) {
                    System::IO::File::Copy(serverMap[name]->FullName, localMap[name]->FullName, true);
                }
            }
            else if (!inLocal && inServer) {
                // Только на сервере -> копируем локально
                String^ dest = System::IO::Path::Combine(localDir, name);
                System::IO::File::Copy(serverMap[name]->FullName, dest, true);
            }
            else if (inLocal && !inServer) {
                // Если файл локальный, удаляем
                System::IO::File::Delete(localMap[name]->FullName);
            }
        }

        // Удаление лишних файлов
        for each(String ^ path in localFiles) {
            String^ name = System::IO::Path::GetFileName(path);
            if (!allowedFiles->Contains(name)) {
                try {
                    System::IO::File::Delete(path);
                }
                catch (Exception^ ex) {}
            }
        }
    }
    catch (Exception^ ex) {
        MessageBox::Show("Ошибка синхронизации:\n" + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
}