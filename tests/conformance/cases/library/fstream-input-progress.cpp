/* cf-test
purpose = "Commit consumed shifts across partial input and report a truncated final sequence without losing putback."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals"]
hosted = true
mode = "run"
result = 42
*/
#include <fstream>
#include <locale>
using State = std::mbstate_t;
struct Block : std::codecvt<char, char, State> {
  bool do_always_noconv() const noexcept override { return false; }
  int do_encoding() const noexcept override { return -1; }
  result do_in(State &state, const char *b, const char *e, const char *&n,
               char *dst, char *lim, char *&w) const override {
    n = b;
    w = dst;
    unsigned char &count = *reinterpret_cast<unsigned char *>(&state);
    while (n != e && w != lim) {
      if (*n == '^') {
        ++n;
        ++count;
      } else {
        *w++ = char(*n++ + (count & 1));
        count = 0;
      }
    }
    return count || n != e ? partial : ok;
  }
};
int main() {
  {
    std::ofstream out("test", std::ios::binary);
    for (int i = 0; i < 131; ++i)
      out.put('^');
    out << ")^";
  }
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Block));
  if (!b.open("test", std::ios::in | std::ios::binary))
    return 1;
  if (b.sbumpc() != '*')
    return 2;
  try {
    b.sgetc();
  } catch (const std::ios_base::failure &) {
    return b.sungetc() == '*' && b.sbumpc() == '*' && b.close() ? 42 : 3;
  }
  return 4;
}
