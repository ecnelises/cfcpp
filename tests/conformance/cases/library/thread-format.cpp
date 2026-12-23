/* cf-test
purpose = "Thread identifiers format like stream output with right alignment and dynamic padding."
clauses = ["thread.thread.id", "format.string"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <thread>

#include <format>
#include <sstream>
int main() {
  auto id = std::this_thread::get_id();
  std::ostringstream a;
  std::wostringstream b;
  a << id;
  b << id;
  auto s = a.str();
  auto w = b.str();
  if (std::format("{}", id) != s ||
      std::format("{:{}}", id, s.size() + 2) != std::string("  ") + s)
    return 1;
  return std::format(L"{:*^{}}", id, w.size() + 4) ==
                 std::wstring(L"**") + w + L"**"
             ? 42
             : 2;
}
