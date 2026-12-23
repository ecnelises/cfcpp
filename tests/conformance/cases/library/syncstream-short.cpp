/* cf-test
purpose = "A short transfer of associated output sets badbit."
clauses = ["syncstream.osyncstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
struct Fail : std::streambuf {
  std::streamsize xsputn(const char *, std::streamsize n) override {
    return n - 1;
  }
};
int main() {
  Fail b;
  std::osyncstream s(&b);
  s << 42;
  s.emit();
  return s.bad() ? 42 : 1;
}
