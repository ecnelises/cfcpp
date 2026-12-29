/* cf-test
purpose = "A friend head cannot drop a parameter that already has a default."
clauses = ["temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace N {
template<class T, class V = int> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<class> friend struct ::N::R; // cf-fail
};
int main() {
  X<char> x;
  return N::R<int>{}.get(x);
}
