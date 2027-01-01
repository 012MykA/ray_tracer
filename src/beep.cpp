#include "beep.hpp"

#include <Windows.h>

void beep(uint32_t freq, uint32_t dur) { Beep(freq, dur); }
