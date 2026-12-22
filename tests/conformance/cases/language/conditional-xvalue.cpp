/* cf-test
purpose = "Two xvalues select the common base subobject and preserve the xvalue category"
clauses = ["expr.cond","dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Base {
  int i;
};
struct Derived : Base {};
constexpr int which(Base &&b) { return b.i; }
constexpr int which(const Base &) { return 1; }
int main() {
  Derived d{{42}};
  Base b{5};
  return which(true ? static_cast<Derived &&>(d) : static_cast<Base &&>(b));
}
