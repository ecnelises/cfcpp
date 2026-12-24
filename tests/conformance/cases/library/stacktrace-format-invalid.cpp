/* cf-test
purpose = "Reject precision on an entry and nonempty format specifications on a complete trace."
clauses = ["stacktrace.format"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <stacktrace>
int main() {
  auto s = std::stacktrace::current();
  int n = 0;
  try {
    std::vformat("{:.4}", std::make_format_args(s[0]));
  } catch (const std::format_error &) {
    ++n;
  }
  try {
    std::vformat("{:>8}", std::make_format_args(s));
  } catch (const std::format_error &) {
    ++n;
  }
  return n == 2 ? 42 : 1;
}
