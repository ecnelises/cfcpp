/* cf-test
purpose = "The get area observes appended formatted output and a separate terminator."
clauses = ["depr.strstream.cons", "depr.strstream.oper", "depr.strstreambuf.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  std::strstream s;
  s << 40 << ' ' << 2 << std::ends;
  int a, b;
  s >> a >> b;
  if (!s || s.get() != 0 || s.pcount() != 5 ||
      s.get() != std::char_traits<char>::eof())
    return 1;
  s.clear();
  s << "more";
  if (s.peek() != 'm' || s.str()[8] != 'e')
    return 2;
  s.freeze(false);
  return a + b;
}
