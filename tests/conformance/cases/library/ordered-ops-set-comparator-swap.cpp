/* cf-test
purpose = "Exchange the stored comparator with the corresponding tree."
clauses = ["set.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
struct F {
  int sign;
  bool operator()(int a, int b) const { return sign * a < sign * b; }
};
int main() {
  std::set<int, F> a(F{-1}), b(F{1});
  a.insert({42, 1});
  b.insert(20);
  auto p = a.begin();
  a.swap(b);
  b.emplace(0);
  return p == b.begin() && b.key_comp().sign == -1 ? *p : 1;
}
