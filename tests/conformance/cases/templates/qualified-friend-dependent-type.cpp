/* cf-test
purpose = "Compare the type of a dependent constant parameter by the position of the type parameter."
clauses = ["temp.friend", "temp.over.link"]
mode = "run"
result = 42
*/
namespace N {
template<class T, T n> struct R {
  template<class S> int get(S &x) const { return x.v; }
};
} // namespace N
template<class V> class X {
  int v = 42;
  template<class U, U k> friend struct ::N::R;
};
int main() {
  X<char> x;
  return N::R<int, 3>{}.get(x);
}
