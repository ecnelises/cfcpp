/* cf-test
purpose = "Honor a user-supplied conversion facet on file output and input."
clauses = ["filebuf.virtuals","locale.codecvt.virtuals"]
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
int main() {
  std::locale loc(std::locale::classic(), new Shift);
  {
    std::ofstream s;
    s.imbue(loc);
    s.open("test");
    s << "*";
  }
  {
    std::ifstream s("test");
    if (s.get() != '+')
      return 1;
  }
  std::ifstream s;
  s.imbue(loc);
  s.open("test");
  return s.get();
}
