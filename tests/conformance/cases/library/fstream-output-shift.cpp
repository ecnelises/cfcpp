/* cf-test
purpose = "Retry a character after a facet returns ok with only a state-generated prefix."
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
  result do_out(State &state, const char *b, const char *e, const char *&n,
                char *dst, char *lim, char *&w) const override {
    n = b;
    w = dst;
    if (!*reinterpret_cast<unsigned char *>(&state) && n != e && w != lim) {
      *w++ = '4';
      *reinterpret_cast<unsigned char *>(&state) = 1;
      return ok;
    }
    while (n != e && w != lim)
      *w++ = *n++;
    return n == e ? ok : partial;
  }
};
int main() {
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Prefix));
  if (!b.open("test", std::ios::out | std::ios::binary))
    return 1;
  if (b.sputc('2') == -1)
    return 2;
  if (!b.close())
    return 3;
  std::ifstream s("test", std::ios::binary);
  int x = 0;
  return s >> x ? x : 4;
}
