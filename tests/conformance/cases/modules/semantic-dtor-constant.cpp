/* cf-test
purpose = "Run an imported explicit destructor call during constant evaluation."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_constant.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_constant;
struct Item {
  int *ptr;
  constexpr ~Item() { ++*ptr; }
};
union Slot {
  Item v;
  constexpr Slot(int *p) : v{p} {}
  constexpr ~Slot() {}
};
constexpr int run() {
  int n = 41;
  Slot s(&n);
  end(&s.v);
  return n;
}
static_assert(run() == 42);
int main() { return run(); }
