/* cf-test
purpose = "Evaluate only the selected receiver of a conditional expression."
clauses = ["expr.ref", "expr.cond"]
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
  auto cb = true ? get().f : get().f;
  return seen == 1 ? cb(41) : 1;
}
