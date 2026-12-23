/* cf-test
purpose = "Find both non-member accessors by ADL when only one member exists."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace values {
struct Range { int a[2]; int begin; };
int *begin(Range &r) { return r.a; }
int *end(Range &r) { return r.a + 2; }
}
int *begin(values::Range &) = delete;
int *end(values::Range &) = delete;
int main() {
  values::Range r{{19, 23}, 0};
  int sum = 0;
  for (auto &n : r)
    sum += n;
  return sum;
}
