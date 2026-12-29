/* cf-test
purpose = "Matching a qualified class template requires more than both constraints being true."
clauses = ["temp.constr.decl", "temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace N {
template<class T>
  requires(sizeof(T) > 0)
struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<class U>
    requires(sizeof(U) > 1)
  friend struct ::N::R; // cf-fail
};
int main() {
  X<char> x;
  return N::R<int>{}.get(x);
}
