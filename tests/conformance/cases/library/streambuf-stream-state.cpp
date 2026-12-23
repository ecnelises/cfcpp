/* cf-test
purpose = "Distinguish end of file from failure, then replace the stream buffer."
clauses = ["iostate.flags","basic.ios.members"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
struct B : std::streambuf {};
int main() {
  B b;
  std::ios s(&b);
  s.setstate(s.eofbit);
  if (!s.eof() || s.good() || s.fail() || !s)
    return 0;
  s.setstate(s.failbit);
  if (!s.eof() || !s.fail() || s.bad() || s)
    return 1;
  s.clear();
  if (!s.good() || s.rdbuf(nullptr) != &b || !s.bad())
    return 2;
  return s.rdbuf(&b) == nullptr && s.good() ? 42 : 3;
}
