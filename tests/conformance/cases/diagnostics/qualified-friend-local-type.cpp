/* cf-test
purpose = "Distinguish int and long constant parameters even on a target where both have 32 bits."
clauses = ["temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace N {
template<long T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
template<class V> class X {
  int v = 42;
  template<int> friend struct R; // cf-fail
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<1>{}.get(x);
}
