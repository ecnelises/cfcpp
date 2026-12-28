/* cf-test
purpose = "Retain the namespace of an exported alias when looking up a qualified destructor."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_id.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_id;
union Storage {
  api::Cell<int> value;
  Storage(int *p) : value{p} {}
  ~Storage() {}
};
int main() {
  int n = 41;
  Storage s(&n);
  s.value.api::Handle<int>::~Handle<int>();
  return n;
}
