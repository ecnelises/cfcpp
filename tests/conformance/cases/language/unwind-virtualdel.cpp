/* cf-test
purpose = "Deleting through a virtual base destructor preserves the exception from the derived body."
clauses = ["except.ctor","expr.delete","class.virtual"]
mode = "run"
result = 42
hosted = true
*/
struct Base {
  virtual ~Base() noexcept(false) = default;
};
struct D : Base {
  ~D() noexcept(false) override { throw 42; }
};
int main() {
  Base *p = new D;
  try {
    delete p;
  } catch (int x) {
    return x;
  }
  return 1;
}
