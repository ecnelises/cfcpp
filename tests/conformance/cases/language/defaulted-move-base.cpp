/* cf-test
purpose = "An ignored deleted defaulted move also permits an implicit move of a containing type."
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct Value {
  int n = 1;
  Value() = default;
  Value(const Value&) noexcept : n(42) {}
  Value(Value&&) = delete;
};
struct Holder {
  Value value;
  Holder() = default;
  Holder(const Holder&) = default;
  Holder(Holder&&) = default;
};
struct Derived : Holder {};
int main() {
  Derived a;
  Derived b(static_cast<Derived&&>(a));
  return b.value.n;
}
