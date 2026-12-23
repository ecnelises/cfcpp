/* cf-test
purpose = "Shared copies and replacement destroy the last owned facet exactly once."
clauses = ["locale.cons","locale.facet"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int live;
struct F : std::locale::facet {
  static inline std::locale::id id{};
  int num;
  explicit F(int v, std::size_t refs = 0) : std::locale::facet(refs), num(v) {
    ++live;
  }
  ~F() { --live; }
};
int main() {
  {
    std::locale a(std::locale(), new F(1));
    {
      auto b = a;
      auto c = std::locale(b, new F(20));
      b = c;
      if (live != 2 || std::use_facet<F>(b).num != 20 ||
          std::use_facet<F>(a).num != 1 || !(b == c))
        return 0;
      a = c;
      if (live != 1)
        return 1;
    }
    if (live != 1)
      return 2;
  }
  return !live ? 42 : 3;
}
