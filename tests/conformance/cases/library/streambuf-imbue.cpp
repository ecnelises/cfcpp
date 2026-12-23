/* cf-test
purpose = "Invoke imbue while the old buffer locale remains observable."
clauses = ["streambuf.locales","basic.ios.members"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
struct F : std::locale::facet {
  static inline std::locale::id id{};
};
struct B : std::streambuf {
  bool ok = false;
  void imbue(const std::locale &l) override {
    ok = getloc() == std::locale::classic() && std::has_facet<F>(l);
  }
};
int main() {
  B b;
  std::ios s(&b);
  std::locale l(std::locale(), new F);
  auto old = s.imbue(l);
  return old == std::locale::classic() && b.ok && b.getloc() == l &&
                 s.getloc() == l
             ? 42
             : 0;
}
