#pragma once
#include <cstdint>




namespace Neyrx
{
	class HighResTimer
	{
	public:

		HighResTimer() {}
		~HighResTimer() {}

		HighResTimer(const HighResTimer&) = delete;
		HighResTimer& operator=(const HighResTimer) = delete;

		// Sleeps roughly Microseonds long. Precision depends on OS (see per-OS .cpp files)
		void SleepForMicroseconds(uint64_t Microseconds);

	private:

		// Windows: holds the mutable timer HANDLE (0 = none)
		uint64_t m_handle = 0;
	};
}