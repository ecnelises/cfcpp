/* cf-test
purpose = "Decode a narrow source using the selected wide conversion facet."
clauses = ["fs.path.construct", "fs.path.cvt"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <locale>
struct Decode : std::codecvt<wchar_t, char, std::mbstate_t> {
  result do_in(std::mbstate_t &, const char *b, const char *e, const char *&n,
               wchar_t *out, wchar_t *limit, wchar_t *&next) const override {
    next = out;
    for (n = b; n != e && next != limit; ++n)
      *next++ = *n == '!' ? L'界' : wchar_t(*n);
    return n == e ? ok : partial;
  }
};
int main() {
  std::locale custom(std::locale::classic(), new Decode);
  const char *bytes = "x/!";
  std::filesystem::path p(bytes, custom), q(bytes, bytes + 3, custom);
  return p == q && p.u8string() == u8"x/界" ? 42 : 1;
}
