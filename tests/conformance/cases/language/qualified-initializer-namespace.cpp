/* cf-test
purpose = "Find a static function through a namespaced class specialization."
clauses = ["dcl.ambig.res", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct X {
  static int value() { return 42; }
};
namespace lib {
template<class T> struct C : X {};
} // namespace lib
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(lib::C<long>::value());
  return y.n;
}
