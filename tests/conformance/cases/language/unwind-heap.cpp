/* cf-test
purpose = "A delete expression propagates a destructor exception after releasing the storage."
clauses = ["except.ctor","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
struct D {
  ~D() noexcept(false) { throw 42; }
};
int main() {
  try {
    delete new D;
  } catch (int x) {
    return x;
  }
  return 1;
}
