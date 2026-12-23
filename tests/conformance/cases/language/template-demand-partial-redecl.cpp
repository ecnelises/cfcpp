/* cf-test
purpose = "Rebind a forward-declared partial specialization with renamed parameters."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  int a;
};
template <class T> struct X<T *>;
using P = X<long *>;
template <class U> struct X<U *> {
  int i;
};
int main() {
  P p{42};
  return p.i;
}
