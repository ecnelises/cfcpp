/* cf-test
purpose = "A pointer to a forward declaration stays valid after template definition."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct A;
using B = A<int>;
B *p = nullptr;
template <class T> struct A {
  T n;
};
int main() {
  B v{42};
  p = &v;
  return p->n;
}
