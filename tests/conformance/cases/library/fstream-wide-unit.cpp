/* cf-test
purpose = "Let a custom codecvt decide whether a wide code unit can be written independently."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals"]
hosted = true
mode = "run"
result = 42
*/
#include <fstream>
#include <locale>
using State = std::mbstate_t;
struct Units : std::codecvt<wchar_t, char, State> {
  int do_encoding() const noexcept override { return 1; }
  int do_max_length() const noexcept override { return 1; }
  bool do_always_noconv() const noexcept override { return false; }
  result do_out(State &, const wchar_t *b, const wchar_t *e, const wchar_t *&n,
                char *dst, char *lim, char *&w) const override {
    n = b;
    w = dst;
    while (n != e && w != lim) {
      if (*n != wchar_t(0xd83d))
        return error;
      *w++ = '*';
      ++n;
    }
    return n == e ? ok : partial;
  }
  result do_in(State &, const char *b, const char *e, const char *&n,
               wchar_t *dst, wchar_t *lim, wchar_t *&w) const override {
    n = b;
    w = dst;
    while (n != e && w != lim) {
      if (*n != '*')
        return error;
      *w++ = wchar_t(0xd83d);
      ++n;
    }
    return n == e ? ok : partial;
  }
};
int main() {
  std::wfilebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Units));
  if (!b.open("test", std::ios::out | std::ios::binary))
    return 1;
  using T = std::char_traits<wchar_t>;
  if (T::eq_int_type(b.sputc(wchar_t(0xd83d)), T::eof()))
    return 2;
  if (!b.close())
    return 3;
  if (!b.open("test", std::ios::in | std::ios::binary))
    return 4;
  if (b.sbumpc() != T::to_int_type(wchar_t(0xd83d)) ||
      !T::eq_int_type(b.sbumpc(), T::eof()) || !b.close())
    return 5;
  std::ifstream s("test", std::ios::binary);
  return s.get();
}
