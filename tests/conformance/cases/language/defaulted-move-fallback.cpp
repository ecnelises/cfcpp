/* cf-test
purpose = "Ignore a defaulted move constructor defined as deleted and bind a copy instead."
clauses = ["class.copy.ctor", "dcl.fct.def.default"]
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
int main() {
  Holder a;
  Holder b = static_cast<Holder&&>(a);
  return b.value.n;
}
