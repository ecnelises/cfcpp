/* cf-test
purpose = "A renamed head can omit the prior default while declaring the same primary."
clauses = ["temp.friend", "temp.over.link"]
mode = "run"
result = 42
*/
namespace N {
template<class T, class V = int> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<typename, typename> friend struct ::N::R;
};
int main() {
  X<char> x;
  return N::R<int>{}.get(x);
}
