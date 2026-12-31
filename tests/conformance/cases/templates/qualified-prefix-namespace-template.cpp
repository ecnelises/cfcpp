/* cf-test
purpose = "Register a local declared with a namespace-qualified disambiguated template-id when checking the function body."
clauses = ["basic.lookup.qual", "temp.res"]
mode = "run"
result = 42
*/
namespace S {
template<class> struct A {
  int x = 42;
};
} // namespace S
template<class> int g() {
  S::template A<int> v;
  return v.x;
}
int main() { return g<int>(); }
