/* cf-test
purpose = "Defaults inherited from separate declarations bind positions even when the final declaration swaps names."
clauses = ["temp.param", "temp.arg", "temp.inst"]
mode = "run"
result = 42
*/
template<class T, class U, class V = U *> struct Hold;
template<class X, class Y = X, class Z> struct Hold;
using Pending = Hold<int>;
template<class U, class T, class V> struct Hold { T a; V b; };
int main() {
  int i = 22;
  Pending p{20, &i};
  Hold<int, int, int *> &other = p;
  return other.a + *other.b;
}
