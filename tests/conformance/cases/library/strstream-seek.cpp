/* cf-test
purpose = "Seek validation is atomic and the readable high water mark survives a rewrite."
clauses = ["depr.strstreambuf.virtuals", "depr.strstreambuf.members"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  using S = std::ios;
  char s[8]{};
  std::strstreambuf b(s, 8, s);
  b.sputn("abcdef", 6);
  if (b.pubseekoff(1, S::beg) != 1 || b.pcount() != 1 || b.sbumpc() != 'b')
    return 1;
  if (b.pubseekoff(0, S::cur) != -1 || b.pubseekpos(9) != -1 ||
      b.pubseekoff(-9, S::end, S::out) != -1)
    return 2;
  if (b.pubseekpos(-1, S::in) != -1 || b.pubseekoff(0, S::beg, S::app) != -1)
    return 3;
  if (b.sgetc() != 'c' || b.pcount() != 1 || b.sputc('B') != 'B' || s[1] != 'B')
    return 4;
  if (b.pubseekoff(-1, S::cur, S::in) != 1 || b.sbumpc() != 'B')
    return 5;
  if (b.pubseekoff(-1, S::end, S::out) != 7 || b.sputc('Z') != 'Z' ||
      b.sputc('!') != -1)
    return 6;
  return b.pubseekpos(7, S::in) == 7 && b.sgetc() == 'Z' ? 42 : 7;
}
