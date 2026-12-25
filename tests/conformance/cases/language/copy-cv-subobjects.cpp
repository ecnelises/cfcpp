/* cf-test
purpose = "An implicit const copy selects different overloads for mutable and ordinary members."
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  constexpr Value() : n(0) {}
  constexpr Value(Value&) : n(17) {}
  constexpr Value(const Value&) noexcept : n(25) {}
};
struct Pair { Value first; mutable Value second; };
constexpr int test() {
  Pair a{};
  Pair b = a;
  return b.first.n + b.second.n;
}
static_assert(test() == 42);
int main() { return test(); }
