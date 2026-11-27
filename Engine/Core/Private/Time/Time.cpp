#include "Neyrx/Core/Time/Time.h"
#include <cassert>

// ==========================================================================================================
// NX_Time
// ==========================================================================================================

namespace Neyrx
{
	static SteadyTimePoint g_startTime{};
	static bool g_bTimeInitailize = false;

	double ToSeconds(SteadyClock::duration Duration) { return std::chrono::duration<double>(Duration).count(); }
	double ToMilliseconds(SteadyClock::duration Duration) { return std::chrono::duration<double, std::milli>(Duration).count(); }




	void InitializeTime()
	{
		g_startTime = SteadyClock::now();
		g_bTimeInitailize = true;
	}




	double GetElapsedSeconds()
	{
		assert(g_bTimeInitailize == true && "NX_Time not initialized");

		return ToSeconds(SteadyClock::now() - g_startTime);
	}




	double GetElapsedMilliseconds()
	{
		assert(g_bTimeInitailize == true && "NX_Time not initialized");

		return ToMilliseconds(SteadyClock::now() - g_startTime);
	}




	double GetDurationSeconds(SteadyTimePoint TimePoint)
	{
		assert(g_bTimeInitailize == true && "NX_Time not initialized");

		return ToSeconds(TimePoint - g_startTime);
	}




	double GetDurationMilliseconds(SteadyTimePoint TimePoint)
	{
		assert(g_bTimeInitailize == true && "NX_Time not initialized");

		return ToMilliseconds(TimePoint - g_startTime);
	}
}