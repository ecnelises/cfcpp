/* cf-test
purpose = "Bind a dependent destructor to the type of the imported function parameter."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_param.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_param;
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
  end(&s.v);
  return count;
}
