/* cf-test
purpose = "Reject a different constant parameter type even for a value representable in both types."
clauses = ["temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace N {
template<long T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<int> friend struct ::N::R; // cf-fail
};
int main() {
  X<char> x;
  return N::R<1>{}.get(x);
}
