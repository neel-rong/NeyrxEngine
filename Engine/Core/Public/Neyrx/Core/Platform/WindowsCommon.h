#pragma once

// Priavte: Only Windows .cpp files should include this. This is the only place window.h should come in

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif // !WIN32_LEAN_AND_MEAN

#ifndef NOMINMAX
#define NOMINMAX
#endif // !NOMINAMX

#include <Windows.h>
#include <cstdint>




static_assert(sizeof(HANDLE) <= sizeof(uintptr_t), "WindowsCommon: Handle must fit in uintptr_");

namespace Neyrx
{
	inline HANDLE ToNativeHandle(uintptr_t Value) noexcept
	{
		return reinterpret_cast<HANDLE>(Value);
	}

	inline uintptr_t FromNativeHandle(HANDLE Handle) noexcept
	{
		return reinterpret_cast<uintptr_t>(Handle);
	}
}