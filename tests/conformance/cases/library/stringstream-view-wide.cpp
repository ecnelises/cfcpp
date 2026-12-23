/* cf-test
purpose = "Construct a wide string stream from wstring_view."
clauses = ["stringstream.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
#include <string_view>
int main() {
  std::wstring_view a = L"a b";
  std::wstringstream s(a);
  std::wstring x, y;
  s >> x >> y;
  return x == L"a" && y == L"b" ? 42 : 1;
}
