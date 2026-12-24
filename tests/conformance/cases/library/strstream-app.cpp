/* cf-test
purpose = "Append consumes the remaining capacity of the caller's array."
clauses = ["depr.ostrstream.cons", "depr.ostrstream.members", "depr.strstream.cons"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  char s[] = "old...!";
  s[3] = 0;
  std::ostrstream out(s, 6, std::ios::app);
  if (out.pcount() != 0 || out.str() != s)
    return 1;
  out << "new";
  if (!out || out.pcount() != 3 || s[4] != 'e')
    return 2;
  out.put('?');
  if (!out.bad() || s[6] != '!')
    return 3;
  s[3] = 0;
  std::strstream io(s, 6, std::ios::app);
  io << "xyz";
  char copy[6];
  io.read(copy, 6);
  return io && copy[0] == 'o' && copy[5] == 'z' && io.pcount() == 3 &&
                 s[6] == '!'
             ? 42
             : 4;
}
