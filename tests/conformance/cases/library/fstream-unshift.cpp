/* cf-test
purpose = "Produce a termination sequence over multiple partial conversion calls."
clauses = ["filebuf.members","locale.codecvt.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
using State = std::mbstate_t;
struct Shift : std::codecvt<char, char, State> {
  bool do_always_noconv() const noexcept override { return false; }
  result do_out(State &, const char *b, const char *e, const char *&next,
                char *out, char *limit, char *&last) const override {
    next = b;
    last = out;
    while (next != e && last != limit) {
      *last++ = char(*next++ + 1);
    }
    return next == e ? ok : partial;
  }
  result do_in(State &, const char *b, const char *e, const char *&next,
               char *out, char *limit, char *&last) const override {
    next = b;
    last = out;
    while (next != e && last != limit) {
      *last++ = char(*next++ - 1);
    }
    return next == e ? ok : partial;
  }
};
struct Ending : Shift {
  mutable int n = 0;
  result do_unshift(State &, char *out, char *limit,
                    char *&last) const override {
    last = out;
    if (last == limit)
      return partial;
    *last++ = n++ ? '2' : '4';
    return n < 2 ? partial : ok;
  }
};
int main() {
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Ending));
  b.open("test", std::ios::out);
  b.sputc(' ');
  if (!b.close() || b.is_open())
    return 1;
  std::ifstream s("test");
  if (s.get() != '!')
    return 2;
  int v = 0;
  return s >> v ? v : 3;
}
