/* cf-test
purpose = "Independently spelled type aliases share one completed record."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
};
using B = A<int>;
using C = B;
int main() {
  C v{42};
  B *p = &v;
  return p->n;
}
