/* cf-test
purpose = "Mask flag updates and return the previous set of flags."
clauses = ["fmtflags.state"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::ios s(nullptr);
  using B = std::ios_base;
  auto orig = s.flags();
  if (s.setf(B::left) != orig || !(s.flags() & B::left))
    return 0;
  auto f = s.flags();
  if (s.setf(B::hex | B::uppercase, B::basefield) != f ||
      ((s.flags() & B::basefield) != B::hex) || (s.flags() & B::uppercase))
    return 1;
  s.unsetf(B::adjustfield);
  return s.flags(B::oct) == (B::skipws | B::hex) && s.flags() == B::oct ? 42
                                                                        : 2;
}
