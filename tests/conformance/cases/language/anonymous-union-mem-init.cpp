/* cf-test
purpose = "Select one active variant from a constexpr constructor initializer."
clauses = ["class.union.anon","class.base.init"]
mode = "run"
result = 42
*/
struct S {
  union {
    int i;
    int j;
  };
  constexpr S(int n) : j(n) {}
  constexpr int value() const { return j; }
};
static_assert(S(42).value() == 42);
int main() {
  S s(42);
  return s.value();
}
