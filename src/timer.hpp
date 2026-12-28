#pragma once

#include <chrono>

class Timer {
 private:
  using Clock = std::chrono::high_resolution_clock;

 public:
  Timer() { Reset(); }

  void Reset() { m_Start = Clock::now(); }

  float ElapsedSeconds() const {
    return std::chrono::duration<float>(Clock::now() - m_Start).count();
  }

  float ElapsedMilliseconds() const {
    return std::chrono::duration<float, std::milli>(Clock::now() - m_Start)
        .count();
  }

 private:
  std::chrono::time_point<Clock> m_Start;
};
