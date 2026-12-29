/* cf-test
purpose = "A qualified class template friend cannot change a type parameter into an integer."
clauses = ["temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace N {
template<class T> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<int U> friend struct ::N::R; // cf-fail
};
int main() {
  X<char> x;
  return N::R<int>{}.get(x);
}
