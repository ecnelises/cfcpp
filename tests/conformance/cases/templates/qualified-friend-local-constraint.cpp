/* cf-test
purpose = "Rename parameters of equivalent leading requires-clauses during namespace lookup."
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
template<class V> class X {
  int v = 42;
  template<class U>
    requires(sizeof(U) > 0)
  friend struct R;
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<int>{}.get(x);
}
