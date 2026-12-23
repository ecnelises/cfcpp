/* cf-test
purpose = "A fixed width conversion needs no unshift sequence during a seek."
clauses = ["filebuf.virtuals"]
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
struct Count : Shift {
  int &n;
  Count(int &n) : n(n) {}
  result do_unshift(State &, char *out, char *, char *&last) const override {
    last = out;
    ++n;
    return noconv;
  }
};
int main() {
  int n = 0;
  std::filebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Count(n)));
  b.open("test", std::ios::out);
  b.sputc(' ');
  auto p = b.pubseekoff(0, std::ios::beg);
  b.close();
  return n == 0 && p == std::streampos(0) ? 42 : 1;
}
