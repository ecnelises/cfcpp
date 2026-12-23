/* cf-test
purpose = "Apply masks and range searches to a narrow character sequence."
clauses = ["facet.ctype.char.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  using M = std::ctype_base;
  auto &f = std::use_facet<std::ctype<char>>(std::locale());
  const char s[] = "ab 09z";
  M::mask m[6]{};
  if (f.is(s, s + 6, m) != s + 6)
    return 1;
  if (!(m[2] & M::space) || !(m[4] & M::digit) || (m[5] & M::xdigit))
    return 2;
  return f.scan_is(M::digit, s, s + 6) == s + 3 &&
                 f.scan_not(M::alpha, s, s + 6) == s + 2
             ? 42
             : 3;
}
