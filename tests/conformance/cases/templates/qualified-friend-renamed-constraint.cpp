/* cf-test
purpose = "A qualified redeclaration with a leading constraint still grants private access."
clauses = ["temp.constr.decl", "temp.friend", "temp.over.link"]
mode = "run"
result = 42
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
    requires(sizeof(U) > 0)
  friend struct ::N::R;
};
int main() {
  X<char> x;
  return N::R<int>{}.get(x);
}
