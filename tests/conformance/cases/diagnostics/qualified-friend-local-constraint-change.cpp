/* cf-test
purpose = "A friend found without qualification must preserve its constraint expression."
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
template<class V> class X {
  int v = 42;
  template<class U>
    requires(sizeof(U) > 1)
  friend struct R; // cf-fail
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<int>{}.get(x);
}
