/* cf-test
purpose = "Format wide output and retain a deferred line ending until emission."
clauses = ["syncstream.osyncstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::wostringstream b;
  std::wosyncstream s(b.rdbuf());
  s << L"蓝" << std::hex << 42 << std::endl;
  if (!b.str().empty())
    return 1;
  s.emit();
  return b.str() == L"蓝2a\n" ? 42 : 2;
}
