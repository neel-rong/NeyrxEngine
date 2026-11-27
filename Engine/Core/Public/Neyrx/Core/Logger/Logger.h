#pragma once
#include <string_view>
#include <chrono>
#include <array>
#include <thread>
#include <cassert>
#include <semaphore>
#include <memory>
#include <Windows.h>

#include "Neyrx/Core/Container/Queue.h"
#include "Neyrx/Core/Logger/LogDataStructures.h"
#include "Neyrx/Core/Logger/Sink.h"
#include "Neyrx/Core/Time/HighResTimer.h"

#include <iostream>// temp
#include <stdio.h> // temp

namespace Neyrx
{
	// ==========================================================================================================
	// Logger Back End
	// ==========================================================================================================

	class Logger
	{
	public:

		Logger() : m_loggerThreadRegistry()
		{
			m_fileSinkPtr.get()->Initialize();
			AddSink(m_fileSinkPtr.get());
		}

		// =====================================
		// Member Functions
		// =====================================

		void Initialize();
		void AddSink(ILoggerSink* InSink);
		void RegisterLogQueue();

		LogThreadContext* GetLogThreadContext();
		uint64_t GetInvertedCount();
		uint64_t GetSkippedCount();
		inline uint64_t GetSequenceCount()
		{
			return m_globalSequenceNumber.load(std::memory_order_relaxed);
		}
		bool IsIdle() const;

		void TryAndPublishLogData();




		// Queue Message ------------------------------------------------------------------------------------------------------------
		template<FixedString Format, typename... Args>
		void QueueMessage(LogCategory InCategory, LogLevel InLevel, Args&&... InArgs)
		{
			// TODO - uncomment after development
			/*LogThreadContext* context = GetLogThreadContext();

			while (context->ThreadQueue.IsFull())
			{
				std::this_thread::yield();
			}*/

			using Holder = LogFormatMetadataHolder<Format, Args...>;

			constexpr auto ArgumentCount = GetSpecifierCount<Format>();

			static_assert(sizeof...(Args) == ArgumentCount,
				"Format specifier count does not match argument count");

			static_assert(ArgumentCount <= 8,
				"Argument count exceeded limit of 8");


			const SteadyTimePoint start = SteadyClock::now();

			uint64_t sequenceNumber = m_globalSequenceNumber.fetch_add(1, std::memory_order_relaxed);

			if (!g_threadContext->ThreadQueue.Enqueue(LogData(sequenceNumber,
				InCategory,
				InLevel,
				Holder::FormatString.Value,
				Holder::Metadata.Operations.data(),
				Holder::Metadata.OperationCount,
				Holder::Metadata.ArgumentCount,
				Holder::Metadata.LogSize,
				Holder::Metadata.StringArgumentCount,
				std::forward<Args>(InArgs)...)
				))
			{
				std::cout << "Queue Failed for Seq: " << sequenceNumber << "\n";
			}

			const SteadyTimePoint end = SteadyClock::now();

			const auto& duration = end - start;
			if (duration > std::chrono::milliseconds(1))
				std::cout << "Queue Duration: " << duration << "\n";
		}

	private:

		// =====================================
		// Member Parameters
		// =====================================

		LoggerThreadRegistry m_loggerThreadRegistry;
		inline static thread_local LogThreadContext* g_threadContext = nullptr;
		std::atomic<size_t> m_QueueIndex{ 0 };
		const size_t m_MaxQueueCount = NumberOfThreads;

		OrderedLogWindow m_orderedLogWindow;

		std::atomic<uint64_t> m_globalSequenceNumber{ 0 };
		std::atomic<uint64_t> m_lastConsumedSequenceNumber = InvalidSequenceNumber;

		std::vector<ILoggerSink*> m_sinks;

		HighResTimer m_highResTimer;

		uint64_t PublishCursor_Start = InvalidSequenceNumber;
		uint64_t PublishCursor_End = InvalidSequenceNumber;

		std::unique_ptr<Win32FileSink> m_fileSinkPtr =
			std::make_unique<Win32FileSink>();
	};

	extern Neyrx::Logger NX_Logger;
};






#define NX_LOG_INFO Neyrx::LogLevel::Info
#define NX_LOG_WARNING Neyrx::LogLevel::Warning
#define NX_LOG_ERROR Neyrx::LogLevel::Error
#define NX_LOG_FATAL Neyrx::LogLevel::Fatal

#define NX_LOG_TEMP Neyrx::LogCategory::Temp

#define NX_LOG(CATEGORY, LEVEL, FORMAT, ...)  Neyrx::NX_Logger.QueueMessage<FORMAT>(CATEGORY, LEVEL __VA_OPT__(,) __VA_ARGS__);