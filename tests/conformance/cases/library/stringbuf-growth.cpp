/* cf-test
purpose = "Rebind the get cursor after growing beyond short storage."
clauses = ["stringbuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <limits>
#include <sstream>
#include <string>
#include <utility>
int main() {
  std::stringbuf b("xy", std::ios::ate | std::ios::in | std::ios::out);
  b.sbumpc();
  for (int i = 0; i < 96; ++i)
    b.sputc(char('0' + i % 10));
  // An implementation may offer spare put positions without moving
  // egptr() for each sputc. Test extraction through underflow as well.
  if (b.sgetc() != 'y' || b.view().size() != 98 || b.view().back() != '5')
    return 1;
  char tail[97]{};
  if (b.sgetn(tail, 97) != 97 || tail[0] != 'y')
    return 2;
  for (int i = 0; i < 96; ++i)
    if (tail[i + 1] != char('0' + i % 10))
      return 3;
  return b.sgetc() == std::char_traits<char>::eof() ? 42 : 4;
}
