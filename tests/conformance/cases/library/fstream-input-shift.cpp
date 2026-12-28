/* cf-test
purpose = "Preserve the unconsumed external byte and conversion position when a facet reads a character from state."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals"]
hosted = true
mode = "run"
result = 42
*/
#include <fstream>
#include <locale>
using State = std::mbstate_t;
struct Prefix : std::codecvt<char, char, State> {
  bool do_always_noconv() const noexcept override { return false; }
  int do_encoding() const noexcept override { return -1; }
  result do_in(State &state, const char *b, const char *e, const char *&n,
               char *dst, char *lim, char *&w) const override {
    n = b;
    w = dst;
    if (n == e || w == lim)
      return partial;
    unsigned char &phase = *reinterpret_cast<unsigned char *>(&state);
    if (phase == 0) {
      if (*n != '!')
        return error;
      ++n;
      phase = 1;
      return ok;
    }
    if (phase == 1) {
      *w++ = '4';
      phase = 2;
      return partial;
    }
    while (n != e && w != lim)
      *w++ = *n++;
    return n == e ? ok : partial;
  }
};
int main() {
  {
    std::ofstream out("test", std::ios::binary);
    out << "!2";
  }
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Prefix));
  if (!b.open("test", std::ios::in | std::ios::binary))
    return 1;
  if (b.sgetc() != '4')
    return 2;
  auto p = b.pubseekoff(0, std::ios::cur);
  if (p != std::streampos(0) || b.sbumpc() != '4')
    return 3;
  auto q = b.pubseekoff(0, std::ios::cur);
  if (q != std::streampos(1) || b.sbumpc() != '2' || b.sgetc() != -1)
    return 4;
  if (b.pubseekpos(q) != q || b.sbumpc() != '2')
    return 5;
  if (b.pubseekpos(p) != p || b.sbumpc() != '4' || b.sbumpc() != '2')
    return 6;
  return b.close() ? 42 : 7;
}
