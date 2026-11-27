#include <format>
#include <span>
#include <chrono>
#include <filesystem>
#include <string>

#include "Neyrx/Core/Logger/Sink.h"
#include "Neyrx/Core/Filesystem/File.h"
#include "Neyrx/Core/Filesystem/Path.h"
#include "Neyrx/Core/Time/Time.h"



namespace Neyrx
{

	// ==========================================================================================================
	// Console Sink
	// ==========================================================================================================

	LogPublishState ConsoleSink::Write(LogArena& Arena)
	{
		return LogPublishState::SUCCESS;
	}




	// ==========================================================================================================
	// File Sink
	// ==========================================================================================================

	bool Win32FileSink::Initialize()
	{
		m_directory = GetSaveDirectory() / "Logs";

		std::error_code errc;
		std::filesystem::create_directories(m_directory, errc);
		if (errc) return false;

		m_basePath = m_directory / "NX_Log.log";
		return Rotate();
	}




	LogPublishState Win32FileSink::Write(LogArena& Arena)
	{
		const std::span<const char> data = Arena.GetData();

		// Log File Rotation
		if (m_bytesWritten> 0 && m_bytesWritten + data.size() > g_fileSizeMax) Rotate();

		std::size_t written = 0;
		if (!m_file.Write(data.data(), data.size(), &written)) return LogPublishState::INVALID_INTERNAL_STATE;

		m_bytesWritten += written;

		return LogPublishState::SUCCESS;
	}




	void Win32FileSink::FlushOS()
	{
		m_file.Flush();
	}




	FileHandle Win32FileSink::GetHandleForCrash() const noexcept { return m_file.GetNativeHandle(); }




	bool Win32FileSink::Rotate()		// File Rotation
	{
		namespace fs = std::filesystem;

		m_file.Close();

		// Archieve File (if present) and recreate it.
		if (TryArchive(m_basePath))
		{
			m_activePath = m_basePath;
			m_bytesWritten = 0;
			return m_file.Open(m_activePath, FileMode::WriteCreateNew) == FileResult::Success;
		}

		// Fall back, if base file is locked
		for (int attempt = 0; attempt < g_maxFallbackAttempts; ++attempt)
		{
			const fs::path candidate = GetTimeStampedPath(SystemClock::now());
			const FileResult result = m_file.Open(candidate, FileMode::WriteCreateNew);

			if (result == FileResult::Success)
			{
				m_activePath = candidate;
				m_bytesWritten = 0;
				return true;
			}

			// Lost a race for the name, loop and recompute.

			// Any other error, wont be fixed by a different name.
			if (result != FileResult::AlreadyExists) return false;
		}

		return false;
	}




	bool Win32FileSink::TryArchive(const std::filesystem::path& Path)
	{
		namespace fs = std::filesystem;

		std::error_code errc;
		if (!fs::exists(Path, errc)) return !errc;

		fs::rename(Path, GetBackupPath(Path), errc);
		return !errc;
	}




	std::filesystem::path Win32FileSink::GetBackupPath(const std::filesystem::path& Path)
	{
		namespace fs = std::filesystem;
		using namespace std::chrono;

		std::error_code errc;
		const auto fileTime = fs::last_write_time(Path, errc);
		return GetTimeStampedPath(errc ? system_clock::now() : clock_cast<system_clock>(fileTime));
	}




	std::filesystem::path Win32FileSink::GetTimeStampedPath(SystemTimePoint TimePoint)
	{
		namespace fs = std::filesystem;
		using namespace std::chrono;

		const zoned_time local{ current_zone(), floor<seconds>(TimePoint) };

		const std::string stem = m_basePath.stem().string();
		const std::string ext = m_basePath.extension().string();

		fs::path candidate = m_directory / std::format("{}_{:%Y%m%d_%H%M%S}{}", stem, local, ext);

		std::error_code errc;
		for (int i = 1; fs::exists(candidate, errc); ++i)
		{
			candidate = m_basePath.parent_path() / std::format("{}_{:%Y%m%d_%H%M%S}_{}{}", stem, local, i, ext);
		}

		return candidate;
	}
};
