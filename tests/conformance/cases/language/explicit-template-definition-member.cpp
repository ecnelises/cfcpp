/* cf-test
purpose = "Substitute both class and constructor parameters in a definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template <class K> struct C {
  K n;
  template <class T> explicit(sizeof(T) == 1) C(T x);
};
template <class K> template <class U> C<K>::C(U a) : n(a) {}
int main() {
  C<int> c = 21;
  return c.n + C<int>(char(21)).n;
}
