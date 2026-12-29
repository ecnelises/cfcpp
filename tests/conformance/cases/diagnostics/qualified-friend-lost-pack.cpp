/* cf-test
purpose = "A single unnamed type parameter cannot redeclare a parameter pack."
clauses = ["temp.friend", "temp.over.link", "temp.variadic"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace N {
template<class... T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
template<class V> class X {
  int v = 42;
  template<class> friend struct R; // cf-fail
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<int>{}.get(x);
}
