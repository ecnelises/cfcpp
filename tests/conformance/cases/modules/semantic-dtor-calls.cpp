/* cf-test
purpose = "Substitute the type argument of a destructor template-id in an exported function."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_calls.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_calls;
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
