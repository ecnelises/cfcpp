/* cf-test
purpose = "Copy formatting and user words but retain buffer and state."
clauses = ["basic.ios.members","ios.base.storage"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::ios a(nullptr), b(nullptr);
  int i = std::ios::xalloc();
  int x = 7;
  a.iword(i) = 21;
  a.pword(i) = &x;
  a.precision(3);
  a.width(9);
  a.fill('.');
  a.unsetf(a.skipws);
  b.setstate(b.eofbit);
  if (&b.copyfmt(a) != &b)
    return 1;
  b.iword(i) = 14;
  if (!b.eof() || b.good() || b.width() != 9 || b.precision() != 3 ||
      b.fill() != '.' || b.flags() != a.flags())
    return 2;
  return a.iword(i) + b.iword(i) + *static_cast<int *>(b.pword(i));
}
