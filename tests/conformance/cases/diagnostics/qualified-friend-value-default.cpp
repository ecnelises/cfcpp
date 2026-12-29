/* cf-test
purpose = "An unqualified class template friend cannot add a default constant argument."
clauses = ["temp.param", "temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.friend.type"
*/
namespace N {
template<int T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
template<class V> class X {
  int v = 42;
  template<int N = 1> friend struct R; // cf-fail
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<1>{}.get(x);
}
