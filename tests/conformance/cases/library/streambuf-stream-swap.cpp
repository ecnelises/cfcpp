/* cf-test
purpose = "Exchange and move stream state while preserving the specified buffer associations."
clauses = ["basic.ios.members"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
struct B : std::streambuf {};
struct S : std::ios {
  S(B *p) : std::ios(p) {}
  void change(S &s) { swap(s); }
  void take(S &s) { move(s); }
};
int main() {
  B x, y;
  S a(&x), b(&y);
  a.width(42);
  b.setstate(b.eofbit);
  a.change(b);
  if (!a.eof() || !b.good() || a.rdbuf() != &x || b.rdbuf() != &y ||
      b.width() != 42)
    return 1;
  a.take(b);
  return a.rdbuf() == nullptr && b.rdbuf() == &y && a.width() == 42 ? 42 : 2;
}
