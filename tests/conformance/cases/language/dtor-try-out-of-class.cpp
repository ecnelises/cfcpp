/* cf-test
purpose = "An out-of-class destructor handler can consume an exception from a base before the nonthrowing boundary."
clauses = ["except.ctor", "except.handle", "except.pre", "class.dtor", "stmt.return"]
mode = "run"
result = 42
*/
int seen;
struct Base { ~Base() noexcept(false) { throw 42; } };
struct Value : Base { ~Value() noexcept; };
Value::~Value() noexcept try {
} catch (int n) {
  seen = n;
  return;
}
int main() {
  { Value v; }
  return seen;
}
