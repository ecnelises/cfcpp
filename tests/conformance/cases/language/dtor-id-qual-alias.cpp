/* cf-test
purpose = "Resolve a qualified destructor alias in the namespace that supplied its qualifier."
clauses = ["expr.prim.id.dtor", "basic.lookup.qual", "temp.alias", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
namespace ns {
template<class U> using Cell = Box<U>;
}
union U {
  Box<int> b;
  U(int *p) : b{p} {}
  ~U() {}
};
int main() {
  int n = 40;
  U u(&n);
  auto p = &u.b;
  p->ns::Cell<int>::~Cell<int>();
  return n;
}
