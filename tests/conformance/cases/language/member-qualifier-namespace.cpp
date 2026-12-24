/* cf-test
purpose = "Select a namespace-qualified specialization as a base of the object."
clauses = ["expr.ref", "basic.lookup.qual", "temp.local"]
mode = "run"
result = 42
*/
namespace api {
template <class T> struct Base {
  int f() { return 42; }
};
} // namespace api
struct X : api::Base<X> {};
int main() {
  X x;
  return x.api::Base<X>::f();
}
