/* cf-test
purpose = "Reject a default type argument on the qualified friend template head."
clauses = ["temp.param", "temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.friend.type"
*/
namespace N {
template<class T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<class U = int> friend struct ::N::R; // cf-fail
};
int main() {
  X<char> x;
  return N::R<int>{}.get(x);
}
