/* cf-test
purpose = "A return from a destructor handler can consume an exception raised while leaving the body by return."
clauses = ["except.handle", "except.pre", "except.ctor", "class.dtor", "stmt.return"]
mode = "run"
result = 42
*/
int seen;
struct Part {
  ~Part() noexcept(false) { throw 42; }
};
struct Value {
  Part p;
  ~Value() noexcept try {
    return;
  } catch (int n) {
    seen = n;
    return;
  }
};
int main() {
  { Value v; }
  return seen;
}
