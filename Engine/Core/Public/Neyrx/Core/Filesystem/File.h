#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <utility>




namespace Neyrx
{
	enum class FileMode : uint8_t
	{
		Read,
		WriteTruncate,
		WriteAppend,
		WriteCreateNew
	};




	enum class FileResult : uint8_t
	{
		Success,
		AlreadyExists,
		NotFound,
		AccessDenied,
		DiskFailure,
		Failure
	};




	FileResult TranslateError(uint64_t Error);




	struct FileHandle
	{
		static constexpr uint64_t InvalidValue = ~uint64_t(0);

		uint64_t Value = InvalidValue;

		constexpr bool IsValid() const noexcept { return Value != InvalidValue;  }
		constexpr bool operator==(const FileHandle&)const noexcept = default;

	};




	class File
	{
	public:

		File() = default;
		~File() { Close(); }

		File(const File&) = delete;
		File operator=(const File&) = delete;

		File(File&& Other) noexcept :
			m_handle(std::exchange(Other.m_handle, m_handle)) {}

		File& operator=(File&& Other) noexcept
		{
			if (this != &Other)
			{
				Close();
				this->m_handle = std::exchange(Other.m_handle, m_handle);
			}

			return *this;
		}

		FileResult Open(const std::filesystem::path& Path, FileMode Mode);
		void Close() noexcept;

		bool Write(const void* Data, std::size_t Size, std::size_t* OutWritten = nullptr);

		bool Flush();

		uint64_t GetSize() const;

		bool IsOpen() const noexcept;

		FileHandle GetNativeHandle() const noexcept;


	private:

		FileHandle m_handle;
	};
}