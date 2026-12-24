/* cf-test
purpose = "Keep separate implicit states for different restartable conversion functions."
clauses = ["cuchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cuchar>
#include <cwchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  char32_t c;
  wchar_t w;
  if (std::mbrtoc32(&c, "\xce", 1, nullptr) != std::size_t(-2))
    return 1;
  if (std::mbrlen("\xe2", 1, nullptr) != std::size_t(-2))
    return 2;
  if (std::mbrtowc(&w, "Q", 1, nullptr) != 1 || w != 'Q')
    return 3;
  if (std::mbrtoc32(&c, "\xa9", 1, nullptr) != 1 || c != 0x3a9)
    return 4;
  return std::mbrlen("\x82\xac", 2, nullptr) == 2 ? 42 : 5;
}
