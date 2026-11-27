#pragma once

#include <chrono>

namespace Neyrx
{
	using SteadyClock = std::chrono::steady_clock;
	using SteadyTimePoint = SteadyClock::time_point;

	using SystemClock = std::chrono::system_clock;
	using SystemTimePoint = SystemClock::time_point;

	void InitializeTime();

	double GetElapsedSeconds();
	double GetElapsedMilliseconds();
	double GetDurationSeconds(SteadyTimePoint TimePoint);
	double GetDurationMilliseconds(SteadyTimePoint TimePoint);
}