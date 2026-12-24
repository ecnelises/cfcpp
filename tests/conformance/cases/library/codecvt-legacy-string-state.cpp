/* cf-test
purpose = "Carry an explicit user-defined state between different conversion directions."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "depr.conversions.string"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <cstring>
#include <locale>
unsigned counter(const std::mbstate_t &state) {
  unsigned n = 0;
  std::memcpy(&n, &state, sizeof(n));
  return n;
}
unsigned advance(std::mbstate_t &state) {
  auto n = counter(state) + 1;
  std::memcpy(&state, &n, sizeof(n));
  return n - 1;
}
struct Shift : std::codecvt<wchar_t, char, std::mbstate_t> {
  result do_out(state_type &s, const wchar_t *p, const wchar_t *e,
                const wchar_t *&q, char *out, char *limit,
                char *&last) const override {
    q = p;
    last = out;
    while (q != e && last != limit)
      *last++ = static_cast<char>(*q++ + advance(s));
    return q == e ? ok : partial;
  }
  result do_in(state_type &s, const char *p, const char *e, const char *&q,
               wchar_t *out, wchar_t *limit, wchar_t *&last) const override {
    q = p;
    last = out;
    while (q != e && last != limit)
      *last++ = static_cast<wchar_t>(*q++ - advance(s));
    return q == e ? ok : partial;
  }
};
int main() {
  std::wstring_convert<Shift> cv(new Shift, std::mbstate_t{});
  if (cv.to_bytes(L"AA") != "AB" || counter(cv.state()) != 2)
    return 1;
  return cv.from_bytes("CD") == L"AA" && counter(cv.state()) == 4 ? 42 : 2;
}
