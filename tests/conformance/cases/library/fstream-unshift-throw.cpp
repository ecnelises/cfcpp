/* cf-test
purpose = "Rethrow a termination error only after closing the external file."
clauses = ["filebuf.members"]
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
struct Bad : Shift {
  result do_unshift(State &, char *, char *, char *&) const override {
    throw 42;
  }
};
int main() {
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Bad));
  b.open("test", std::ios::out);
  b.sputc(' ');
  try {
    b.close();
  } catch (int v) {
    if (b.is_open() || b.close())
      return 1;
    return v;
  }
  return 2;
}
