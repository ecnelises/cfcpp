/* cf-test
purpose = "Destroy through a pointer to const using the unqualified specialization."
clauses = ["expr.prim.id.dtor", "class.dtor", "expr.ref"]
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
  const auto *q = p;
  q->~Box<int>();
  return n;
}
