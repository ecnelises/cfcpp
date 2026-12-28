/* cf-test
purpose = "Evaluate a dependent arrow receiver once before calling a destructor."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_proxy.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_proxy;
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
struct Pointer {
  Item *p;
  Item *operator->() {
    ++count;
    return p;
  }
};
int main() {
  Slot s(41);
  Pointer p{&s.v};
  end(p, &s.v);
  return count;
}
