#pragma once
#include <Windows.h>
#include <cassert>

#include "Neyrx/Core/Filesystem/File.h"
#include "Neyrx/Core/Platform/WindowsCommon.h"




namespace Neyrx
{
	constexpr std::size_t g_MaxWriteChunk = 1u << 30;




	FileResult TranslateError(uintptr_t Error)
	{
		DWORD word = static_cast<DWORD>(Error);

		switch (word)
		{
		case ERROR_FILE_NOT_FOUND:		return FileResult::NotFound;
		case ERROR_PATH_NOT_FOUND:		return FileResult::NotFound;
		case ERROR_FILE_EXISTS:			return FileResult::AlreadyExists;
		case ERROR_ALREADY_EXISTS:		return FileResult::AlreadyExists;
		case ERROR_ACCESS_DENIED:		return FileResult::AccessDenied;
		case ERROR_DISK_FULL:			return FileResult::DiskFailure;
		case ERROR_HANDLE_DISK_FULL:	return FileResult::DiskFailure;
		default:						return FileResult::Failure;
		}
	}





	FileResult File::Open(const std::filesystem::path& Path, FileMode Mode)
	{
		Close();

		DWORD access = 0;
		DWORD creation = 0;

		switch (Mode)
		{
		case FileMode::Read :				access = GENERIC_READ;			creation = OPEN_EXISTING;	break;
		case FileMode::WriteTruncate :		access = GENERIC_WRITE;			creation = CREATE_ALWAYS;		break;
		case FileMode::WriteAppend:			access = FILE_APPEND_DATA;		creation = OPEN_ALWAYS;		break;
		case FileMode::WriteCreateNew:		access = GENERIC_WRITE;			creation = CREATE_NEW;	break;
		default: assert(false);	return FileResult::Failure;
		}

		const HANDLE handle = ::CreateFileW(Path.c_str(),
			access,
			FILE_SHARE_READ,
			nullptr,
			creation,
			FILE_ATTRIBUTE_NORMAL,
			nullptr);

		if (handle == INVALID_HANDLE_VALUE) return TranslateError(GetLastError());

		m_handle.Value = FromNativeHandle(handle);
		return TranslateError(GetLastError());
	}




	void File::Close() noexcept
	{
		if (!m_handle.IsValid()) return;

		::CloseHandle(ToNativeHandle(m_handle.Value));
		m_handle = FileHandle{};
	}




	bool File::Write(const void* Data, std::size_t Size, std::size_t* OutWritten)
	{
		if (OutWritten) *OutWritten = 0;
		if (!m_handle.IsValid()) return false;
		if (Size == 0) return true;

		assert(Data != nullptr && "File::Write : null data with non-zero size");
		if (Data == nullptr) return false;

		const HANDLE handle = ToNativeHandle(m_handle.Value);
		const char* cursor = static_cast<const char*>(Data);
		std::size_t remaining = Size;

		while (remaining > 0)
		{
			const DWORD chunk = static_cast<DWORD>(std::min<std::size_t>(remaining, g_MaxWriteChunk));
			DWORD wrote = 0;

			if (!WriteFile(handle, cursor, Size, &wrote, nullptr) || wrote == 0) return false;

			cursor += wrote;
			remaining -= wrote;
			if (OutWritten) *OutWritten += wrote;
		}

		return true;
	}




	bool File::Flush()
	{
		if (!m_handle.IsValid()) return false;

		return ::FlushFileBuffers(ToNativeHandle(m_handle.Value)) != 0;
	}




	uint64_t File::GetSize() const
	{
		if (!m_handle.IsValid()) return 0;

		LARGE_INTEGER size{};
		if (!::GetFileSizeEx(ToNativeHandle(m_handle.Value), &size)) return false;

		return static_cast<uint64_t>(size.QuadPart);
	}




	bool File::IsOpen() const noexcept
	{
		return m_handle.IsValid();
	}




	FileHandle File::GetNativeHandle() const noexcept
	{
		return m_handle;
	}
}