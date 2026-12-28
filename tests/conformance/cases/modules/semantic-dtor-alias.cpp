/* cf-test
purpose = "Substitute an alias in a destructor name through an imported function body."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_alias;
union Storage {
  api::Cell<int> value;
  Storage(int *p) : value{p} {}
  ~Storage() {}
};
int main() {
  int n = 41;
  Storage s(&n);
  api::end(&s.value);
  return n;
}
