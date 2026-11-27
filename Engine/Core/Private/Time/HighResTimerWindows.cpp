#include "Neyrx/Core/Time/HighResTimer.h"
#include "Neyrx/Core/Platform/WindowsCommon.h"




namespace Neyrx
{
	void HighResTimer::SleepForMicroseconds(uint64_t Microseconds)
	{
		if (Microseconds == 0) return;

		const HANDLE handle = ToNativeHandle(m_handle);

		LARGE_INTEGER due;
		due.QuadPart = -static_cast<LONGLONG>(Microseconds * 10);		// negative = relative; 100ns units

		if (m_handle && SetWaitableTimer(handle, &due, 0, nullptr, nullptr, FALSE))
		{
			WaitForSingleObject(handle, INFINITE);
		}
		else
		{
			Sleep(1);	// last-resort fallback
		}
	}
}