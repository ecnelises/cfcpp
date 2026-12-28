/* cf-test
purpose = "Grow external storage for a stateful encoding that needs a contiguous shift and payload."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals"]
hosted = true
mode = "run"
result = 42
*/
#include <cstddef>
#include <fstream>
#include <locale>
using State = std::mbstate_t;
struct Block : std::codecvt<char, char, State> {
  bool do_always_noconv() const noexcept override { return false; }
  int do_encoding() const noexcept override { return -1; }
  mutable std::ptrdiff_t previous = 0;
  result do_out(State &, const char *b, const char *e, const char *&n,
                char *dst, char *lim, char *&w) const override {
    n = b;
    w = dst;
    if (n == e)
      return ok;
    if (lim - w < 132) {
      if (lim - w <= previous)
        return error;
      previous = lim - w;
      return partial;
    }
    for (int i = 0; i < 131; ++i)
      *w++ = '^';
    *w++ = *n++;
    return n == e ? ok : partial;
  }
};
int main() {
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Block));
  if (!b.open("test", std::ios::out | std::ios::binary) || b.sputc('*') == -1)
    return 1;
  if (!b.close())
    return 2;
  std::ifstream s("test", std::ios::binary);
  for (int i = 0; i < 131; ++i)
    if (s.get() != '^')
      return 3;
  return s.get();
}
