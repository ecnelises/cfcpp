/* cf-test
purpose = "An explicit operator call also ignores a defaulted move assignment defined as deleted."
clauses = ["class.copy.assign", "over.match"]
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
  b.operator=(static_cast<Holder&&>(a));
  return b.value.n;
}
