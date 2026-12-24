/* cf-test
purpose = "Compute the distance with a distinct sentinel"
clauses = ["stmt.expand", "stmt.ranged"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int a[3];
  constexpr int *begin() { return a; }
  struct Sentinel {
    int *end;
  };
  constexpr Sentinel end() { return {a + 3}; }
};
constexpr bool operator!=(int *p, S::Sentinel s) { return p != s.end; }
int main() {
  S s{{10, 12, 20}};
  int sum = 0;
  template for (auto v : s) { sum += v; }
  return sum;
}
