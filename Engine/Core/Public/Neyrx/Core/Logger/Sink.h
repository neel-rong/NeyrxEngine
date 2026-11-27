#pragma once
#include <cstdio>
#include <cassert>

#include "Neyrx/Core/Logger/LogDataStructures.h"
#include "Neyrx/Core/Filesystem/File.h"

namespace Neyrx
{
	// ==========================================================================================================
	// Logger Sink
	// ==========================================================================================================

	class ILoggerSink
	{
	public:

		virtual ~ILoggerSink() = default;

		virtual bool Initialize() = 0;
		virtual LogPublishState Write(LogArena& Arena) = 0;
		virtual void FlushOS() = 0;
	};




	// ==========================================================================================================
	// Console Sink
	// ==========================================================================================================

	class ConsoleSink : public ILoggerSink
	{
	public:

		virtual ~ConsoleSink() = default;

		virtual LogPublishState Write(LogArena& Arena) override;
	};




	class Win32FileSink : public ILoggerSink
	{
	public:

		Win32FileSink() {};
		virtual ~Win32FileSink() override
		{
			FlushOS();
		}


		virtual bool Initialize() override;
		virtual LogPublishState Write(LogArena& Arena) override;
		virtual void FlushOS() override;
		FileHandle GetHandleForCrash() const noexcept;

	private:

		bool Rotate();		// File Rotation
		bool TryArchive(const std::filesystem::path& Path);
		std::filesystem::path GetBackupPath(const std::filesystem::path& Path);
		std::filesystem::path GetTimeStampedPath(SystemTimePoint TimePoint);


		// Members --------------------------------------------------
		std::filesystem::path m_directory;
		std::filesystem::path m_basePath;
		std::filesystem::path m_activePath;
		File m_file;
		uint64_t m_bytesWritten = 0;

		static constexpr uint64_t g_fileSizeMax = 100ull * 1024 * 1024;
		static constexpr int g_maxFallbackAttempts = 10;
	};
}