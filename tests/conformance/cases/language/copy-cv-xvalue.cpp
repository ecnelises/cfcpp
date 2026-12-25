/* cf-test
purpose = "An xvalue falling back to copy binds the const overload regardless of declaration order."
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
int main() {
  Value a;
  Value b = static_cast<Value&&>(a);
  return b.n + 17;
}
