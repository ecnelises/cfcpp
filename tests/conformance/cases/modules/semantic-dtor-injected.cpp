/* cf-test
purpose = "Resolve an imported injected template name in an explicit destructor call."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_injected.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_injected;
union Storage {
  api::Cell<int> value;
  Storage(int *p) : value{p} {}
  ~Storage() {}
};
int main() {
  int n = 41;
  Storage s(&n);
  s.value.~Cell<int>();
  return n;
}
