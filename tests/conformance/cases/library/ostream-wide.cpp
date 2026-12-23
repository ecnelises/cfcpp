/* cf-test
purpose = "Combine wide strings, widened narrow insertions and a bitset."
clauses = ["ostream.inserters.character"]
mode = "run"
result = 42
hosted = true
*/
#include <ostream>
#include <string>
struct B : std::streambuf {
  char data[120]{};
  B() { setp(data, data + 119); }
};
#include <iomanip>
#include <bitset>
#include <iterator>
#include <string_view>
#include <locale>
struct W : std::wstreambuf {
  wchar_t data[48]{};
  W() { setp(data, data + 47); }
};
int main() {
  W b;
  std::wostream s(&b);
  s << L"wide" << ' ' << 42 << "==" << std::bitset<6>(42) << std::endl;
  return std::wstring(b.data) == L"wide 42==101010\n" ? 42 : 1;
}
