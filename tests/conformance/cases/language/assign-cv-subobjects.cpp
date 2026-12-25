/* cf-test
purpose = "Implicit assignment applies the parameter qualifiers separately to mutable and ordinary members."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Value {
  int n = 0;
  constexpr Value& operator=(Value&) { n = 17; return *this; }
  constexpr Value& operator=(const Value&) noexcept { n = 25; return *this; }
};
struct Pair { Value first; mutable Value second; };
constexpr int test() {
  Pair a, b;
  b = a;
  return b.first.n + b.second.n;
}
static_assert(test() == 42);
int main() { return test(); }
