// Compare the native Win32 and Winsock mappings to portable conditions.
// Numeric values belong to the library's UCRT errno domain.
#include <cstdio>
#include <system_error>

int main() {
  for (int i = 0; i != 16000; ++i) {
    std::error_code code(i, std::system_category());
    auto condition = code.default_error_condition();
    if (condition.category() == std::generic_category())
      std::printf("%d=%d\n", i, condition.value());
    else if (condition.category() != std::system_category() ||
             condition.value() != i)
      return 1;
    if (!(code == condition) || !(condition == code))
      return 2;
  }
  return 42;
}
