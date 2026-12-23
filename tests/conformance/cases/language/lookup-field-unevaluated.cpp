/* cf-test
purpose = "Static member functions can use the declared type of an inherited field."
clauses = ["class.member.lookup", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
double value;
struct Base {
  int value = 0;
};
struct Derived : Base {
  static constexpr int width() { return sizeof(value); }
  static constexpr decltype(value) f() { return 42; }
};
static_assert(Derived::width() == sizeof(int));
int main() { return Derived::f(); }
