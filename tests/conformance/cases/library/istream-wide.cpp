/* cf-test
purpose = "Read a wide string and number from the same stream."
clauses = ["string.io","istream.formatted.arithmetic"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
#include <ios>
#include <iterator>
#include <streambuf>
#include <string>
struct Source : std::streambuf {
  explicit Source(char *s) {
    setg(s, s, s + std::char_traits<char>::length(s));
  }
};
#include <istream>
#include <iomanip>
struct W : std::wstreambuf {
  wchar_t data[11] = L"wide 42!";
  W() { setg(data, data, data + 8); }
};
int main() {
  W b;
  std::wistream s(&b);
  std::wstring name;
  int x = 0;
  s >> name >> x;
  return name == L"wide" && s.get() == L'!' ? x : 1;
}
