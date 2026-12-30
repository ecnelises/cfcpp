/* cf-test
purpose = "Preserve the receiver during a conversion to an explicitly typed pointer."
clauses = ["expr.const", "conv.func"]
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
    int (*cb)(int) = get().f;
    return calls == 1 ? cb(41) : 0;
  }
};
static_assert(Owner{}.test() == 42);
int main() { return Owner{}.test(); }
