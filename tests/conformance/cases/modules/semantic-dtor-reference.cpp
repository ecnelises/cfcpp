/* cf-test
purpose = "End a union member lifetime through a reference in an imported template."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_reference;
int count;
struct Item {
  int n;
  ~Item() { count += n; }
};
union Slot {
  Item v;
  Slot(int n) : v{n} {}
  ~Slot() {}
};
int main() {
  Slot s(42);
  end(s.v);
  return count;
}
