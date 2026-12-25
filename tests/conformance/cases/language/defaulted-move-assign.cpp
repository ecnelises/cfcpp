/* cf-test
purpose = "Ignore a deleted defaulted move assignment during ordinary overload resolution."
clauses = ["class.copy.assign", "dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct Value {
  int n = 1;
  Value& operator=(const Value&) noexcept { n = 42; return *this; }
  Value& operator=(Value&&) = delete;
};
struct Holder {
  Value value;
  Holder& operator=(const Holder&) = default;
  Holder& operator=(Holder&&) = default;
};
int main() {
  Holder a, b;
  b = static_cast<Holder&&>(a);
  return b.value.n;
}
