/* cf-test
purpose = "Evaluate the object in a constant address-of expression."
clauses = ["expr.const", "expr.unary.op"]
mode = "run"
result = 42
*/
struct A {
  static constexpr int f(int n) { return n + 1; }
};
struct Owner {
  int calls = 0;
  A a;
  constexpr A &get() {
    ++calls;
    return a;
  }
  constexpr int test() {
    auto cb = &get().f;
    return calls == 1 ? cb(41) : 0;
  }
};
static_assert(Owner{}.test() == 42);
int main() { return Owner{}.test(); }
