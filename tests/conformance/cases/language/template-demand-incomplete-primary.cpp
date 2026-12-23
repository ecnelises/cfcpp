/* cf-test
purpose = "A defined partial specialization can be used with an incomplete primary."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X;
using P = X<int *>;
template <class U> struct X<U *> {
  int i;
};
int main() {
  P p{42};
  return p.i;
}
