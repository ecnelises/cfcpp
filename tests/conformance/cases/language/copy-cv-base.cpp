/* cf-test
purpose = "A derived copy binds a non-const source as const for the base subobject."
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
struct Derived : Value { mutable Value tail; };
int main() {
  Derived a;
  Derived b(a);
  return b.n + b.tail.n;
}
