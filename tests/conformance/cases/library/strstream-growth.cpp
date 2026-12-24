/* cf-test
purpose = "Reallocating an owned buffer preserves consumed and unread prefixes."
clauses = ["depr.strstreambuf.cons", "depr.strstreambuf.members", "depr.strstreambuf.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  std::strstreambuf b(64);
  b.sputn("abcde", 5);
  if (b.sbumpc() != 'a' || b.sbumpc() != 'b')
    return 1;
  for (int i = 0; i < 3000; ++i)
    if (b.sputc(char('0' + i % 10)) < 0)
      return 2;
  if (b.pcount() != 3005 || b.sbumpc() != 'c' || b.sbumpc() != 'd' ||
      b.sbumpc() != 'e')
    return 3;
  for (int i = 0; i < 3000; ++i)
    if (b.sbumpc() != '0' + i % 10)
      return 4;
  return b.sgetc() == -1 ? 42 : 5;
}
