/* cf-test
purpose = "Use one bound type pattern for repeated specializations in a qualified destructor call."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_qualified.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_qualified;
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
