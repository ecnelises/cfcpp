/* cf-test
purpose = "Preserve the original exception when emit encounters an enabled badbit."
clauses = ["syncstream.osyncstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
struct Bad : std::streambuf {
  std::streamsize xsputn(const char *, std::streamsize) override { throw 42; }
};
int main() {
  Bad b;
  std::osyncstream s(&b);
  s << 42;
  s.exceptions(std::ios::badbit);
  try {
    s.emit();
  } catch (int i) {
    return s.bad() ? i : 1;
  }
  return 2;
}
