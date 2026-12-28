/* cf-test
purpose = "Carry the template template parameter association into the destructor specialization."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_template.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_template;
int n;
template<class T> struct Item {
  T value;
  ~Item() { n = value; }
};
union Slot {
  Item<int> v;
  Slot() : v{42} {}
  ~Slot() {}
};
int main() {
  Slot s;
  end(&s.v);
  return n;
}
