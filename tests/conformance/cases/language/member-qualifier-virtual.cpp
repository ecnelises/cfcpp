/* cf-test
purpose = "Suppress virtual dispatch when a named base declares the virtual function."
clauses = ["expr.ref", "basic.lookup.qual", "class.virtual"]
mode = "run"
result = 42
*/
namespace api {
struct Base {
  virtual int f() { return 42; }
};
} // namespace api
struct X : api::Base {
  int f() override { return 1; }
};
int main() {
  X x;
  return x.api::Base::f();
}
