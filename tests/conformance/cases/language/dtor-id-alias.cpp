/* cf-test
purpose = "An alias specialization can name the same destructor as its class."
clauses = ["expr.prim.id.dtor", "basic.lookup.qual", "temp.alias"]
mode = "run"
result = 42
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
template<class U> using Cell = Box<U>;
union U {
  Box<int> b;
  U(int *p) : b{p} {}
  ~U() {}
};
int main() {
  int n = 40;
  U u(&n);
  auto p = &u.b;
  p->~Cell<int>();
  return n;
}
