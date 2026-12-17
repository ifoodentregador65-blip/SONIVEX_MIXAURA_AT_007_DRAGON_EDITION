#pragma once
#include <array>
#include <atomic>
namespace sonivex {
struct KeyResult{int root=0; bool minor=false; float confidence=0; const char* name="C Major";};
class AutoKey{
public:
  void feedMidi(float midi, float confidence, bool voiced);
  KeyResult result() const;
  void reset();
private:
  std::array<std::atomic<float>,12> hist{}; std::atomic<float> total{0};
};
}
