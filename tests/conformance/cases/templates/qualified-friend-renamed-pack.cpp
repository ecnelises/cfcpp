/* cf-test
purpose = "An unnamed type pack matches a named type pack in the same namespace."
clauses = ["temp.friend", "temp.over.link", "temp.variadic"]
mode = "run"
result = 42
*/
namespace N {
template<class... T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
template<class V> class X {
  int v = 42;
  template<typename...> friend struct R;
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<int>{}.get(x);
}
