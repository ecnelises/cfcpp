/* cf-test
purpose = "End the old element lifetime on increment or view destruction."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int live = 0;
struct Obj {
  int n;
  Obj(int x) : n(x) { ++live; }
  Obj(Obj &&x) : n(x.n) { ++live; }
  ~Obj() { --live; }
};
int main() {
  int a[] = {20, 22};
  int sum = 0;
  {
    auto v = a | std::views::transform([](int i) { return Obj(i); }) |
             std::views::cache_latest;
    auto i = v.begin();
    sum += (*i).n;
    if (live != 1)
      return 1;
    ++i;
    if (live != 0)
      return 2;
    sum += (*i).n;
  }
  return live == 0 ? sum : 3;
}
