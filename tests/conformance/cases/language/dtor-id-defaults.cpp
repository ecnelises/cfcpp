/* cf-test
purpose = "An empty destructor argument list uses the default type."
clauses = ["expr.prim.id.dtor", "temp.param", "class.dtor"]
mode = "run"
result = 42
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
union U {
  Box<int> b;
  U(int *p) : b{p} {}
  ~U() {}
};
int main() {
  int n = 40;
  U u(&n);
  auto p = &u.b;
  u.b.~Box<>();
  return n;
}
