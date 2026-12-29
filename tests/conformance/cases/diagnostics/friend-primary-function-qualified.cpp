/* cf-test
purpose = "Reject qualified lookup of an exclusively hidden primary."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace L {
struct X {
  template<class T> friend int f(T);
};
} // namespace L
int main() {
  return L::f(L::X{}); // cf-fail
}
namespace L {
template<class T> int f(T) { return 42; }
} // namespace L
