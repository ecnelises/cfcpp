/* cf-test
purpose = "Falling off the destructor body starts member destruction before leaving the protected block."
clauses = ["except.pre", "except.handle", "except.ctor", "class.dtor"]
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
  } catch (int n) {
    seen = n;
    return;
  }
};
int main() {
  { Value v; }
  return seen;
}
