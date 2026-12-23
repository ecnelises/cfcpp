/* cf-test
purpose = "Apply the flag, adjustment, base and floating manipulators in sequence."
clauses = ["fmtflags.manip","adjustfield.manip","basefield.manip","floatfield.manip"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::ios s(nullptr);
  using B = std::ios_base;
  std::noboolalpha(std::boolalpha(s));
  std::showpos(std::showbase(std::showpoint(s)));
  std::noskipws(std::unitbuf(std::uppercase(s)));
  std::internal(std::right(std::left(s)));
  std::oct(std::hex(std::dec(s)));
  std::hexfloat(std::fixed(std::scientific(s)));
  return s.flags() == (B::showpos | B::showbase | B::showpoint | B::unitbuf |
                       B::uppercase | B::internal | B::oct | B::floatfield)
             ? 42
             : 1;
}
