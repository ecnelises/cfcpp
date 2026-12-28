/* cf-test
purpose = "After a conversion error or exception, resume in the state of the last successful write."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals"]
hosted = true
mode = "run"
result = 42
*/
#include <fstream>
#include <locale>
using State = std::mbstate_t;
struct Check : std::codecvt<char, char, State> {
  bool do_always_noconv() const noexcept override { return false; }
  int do_encoding() const noexcept override { return -1; }
  result do_out(State &state, const char *b, const char *e, const char *&n,
                char *dst, char *lim, char *&w) const override {
    n = b;
    w = dst;
    unsigned char &value = *reinterpret_cast<unsigned char *>(&state);
    while (n != e && w != lim) {
      ++value;
      if (*n == '?')
        throw 7;
      if (*n == '!')
        return error;
      *w++ = char(*n++ + value);
    }
    return n == e ? ok : partial;
  }
};
int main() {
  std::filebuf b;
  b.pubsetbuf(nullptr, 0);
  b.pubimbue(std::locale(std::locale::classic(), new Check));
  if (!b.open("test", std::ios::out | std::ios::binary) || b.sputc('3') == -1)
    return 1;
  try {
    b.sputc('?');
    return 2;
  } catch (int n) {
    if (n != 7)
      return 3;
  }
  if (b.sputc('!') != -1)
    return 4;
  if (b.sputc('0') == -1 || !b.close())
    return 5;
  std::ifstream s("test", std::ios::binary);
  int value = 0;
  return s >> value ? value : 6;
}
