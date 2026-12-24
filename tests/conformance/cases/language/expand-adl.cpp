/* cf-test
purpose = "Iterate with begin and end from associated namespaces"
clauses = ["stmt.expand", "basic.lookup.argdep"]
mode = "run"
result = 42
years = [26]
*/
namespace N {
struct S {
  int a[2];
};
constexpr int *begin(S &s) { return s.a; }
constexpr int *end(S &s) { return s.a + 2; }
} // namespace N
int main() {
  N::S s{{20, 22}};
  int sum = 0;
  template for (auto n : s) { sum += n; }
  return sum;
}
