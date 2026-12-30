/* cf-test
purpose = "Evaluate three independent member accesses separately."
clauses = ["expr.ref"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static int f(int x) { return x + 1; }
};
int seen;
A global;
A &get() {
  ++seen;
  return global;
}

int main() {
  auto a = get().f;
  auto b = &get().f;
  auto &c = get().f;
  return seen == 3 ? c(b(a(39))) : 0;
}
