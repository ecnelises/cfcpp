/* cf-test
purpose = "Write a termination sequence that needs more contiguous space than the initial conversion buffer."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals", "filebuf.members"]
hosted = true
mode = "run"
result = 42
*/
#include <cstddef>
#include <fstream>
#include <locale>
using State = std::mbstate_t;
struct Ending : std::codecvt<char, char, State> {
  bool do_always_noconv() const noexcept override { return false; }
  int do_encoding() const noexcept override { return -1; }
  result do_out(State &, const char *b, const char *e, const char *&n,
                char *dst, char *lim, char *&w) const override {
    n = b;
    w = dst;
    while (n != e && w != lim)
      *w++ = *n++;
    return n == e ? ok : partial;
  }
  mutable std::ptrdiff_t previous = 0;
  result do_unshift(State &, char *dst, char *lim, char *&w) const override {
    w = dst;
    if (lim - w < 130) {
      if (lim - w <= previous)
        return error;
      previous = lim - w;
      return partial;
    }
    for (int i = 0; i < 129; ++i)
      *w++ = '.';
    *w++ = '*';
    return ok;
  }
};
int main() {
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Ending));
  if (!b.open("test", std::ios::out | std::ios::binary) || b.sputc('A') == -1)
    return 1;
  if (!b.close() || b.is_open())
    return 2;
  std::ifstream s("test", std::ios::binary);
  if (s.get() != 'A')
    return 3;
  for (int i = 0; i < 129; ++i)
    if (s.get() != '.')
      return 4;
  return s.get();
}
