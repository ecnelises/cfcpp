/* cf-test
purpose = "Explicit lengths include embedded nulls and distinguish mutable putback."
clauses = ["depr.istrstream.cons", "depr.istrstream.members", "depr.strstreambuf.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  const char *s = "4\0z";
  std::istrstream a(s, 3);
  if (a.get() != '4' ||
      a.rdbuf()->sputbackc('2') != std::char_traits<char>::eof())
    return 1;
  if (!a.putback('4') || a.get() != '4' || a.get() != 0 || a.get() != 'z' ||
      a.str() != s)
    return 2;
  char t[] = "4\0z";
  std::strstreambuf c(t, 1, 0);
  if (c.sbumpc() != '4' || c.sputc('x') != -1)
    return 5;
  std::istrstream b(t);
  if (b.get() != '4' || !b.putback('2') || t[0] != '2' || b.get() != '2')
    return 3;
  return b.get() == std::char_traits<char>::eof() && b.str() == t ? 42 : 4;
}
