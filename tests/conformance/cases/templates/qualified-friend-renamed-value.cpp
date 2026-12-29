/* cf-test
purpose = "A namespace template with a renamed constant parameter remains the same friend."
clauses = ["temp.friend", "temp.over.link"]
mode = "run"
result = 42
*/
namespace N {
template<int T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
template<class V> class X {
  int v = 42;
  template<int N> friend struct R;
};
} // namespace N
int main() {
  N::X<char> x;
  return N::R<1>{}.get(x);
}
