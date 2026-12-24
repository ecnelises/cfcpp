/* cf-test
purpose = "Format an entry with dynamic padding and a sequence with the stream and string representations."
clauses = ["stacktrace.format", "stacktrace.basic.nonmem", "stacktrace.entry.query"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <sstream>
#include <stacktrace>
int main() {
#line 71 "format.cc"
  auto s = std::stacktrace::current();
  auto item = std::to_string(s[0]);
  if (item != "main at format.cc:71" ||
      std::to_string(s) != std::string("#0 ") + item)
    return 1;
  std::ostringstream os;
  os << s[0] << ' ' << s;
  if (os.str() != std::format("{} {}", s[0], s))
    return 2;
  return std::format("{:*^{}}", s[0], item.size() + 4) ==
                 std::string("**") + item + "**"
             ? 42
             : 3;
}
