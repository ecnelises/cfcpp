/* cf-test
purpose = "A separated put area grows the input sequence when it reaches the end."
clauses = ["depr.strstreambuf.cons", "depr.strstreambuf.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  char s[6] = "ab";
  std::strstreambuf b(s, 4, s + 2);
  if (b.str() != s || b.pcount() || b.in_avail() != 2)
    return 1;
  if (b.sputn("cdefg", 5) != 4 || b.pcount() != 4 || b.in_avail() != 2)
    return 2;
  for (int i = 0; i < 6; ++i)
    if (b.sbumpc() != 'a' + i)
      return 3;
  return b.sgetc() == std::char_traits<char>::eof() ? 42 : 4;
}
