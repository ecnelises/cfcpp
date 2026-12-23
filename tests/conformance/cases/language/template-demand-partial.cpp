/* cf-test
purpose = "A partial specialization visible at the point of use supplies the layout."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int a;
};
using B = A<int *>;
template <class T> struct A<T *> {
  int b = 42;
};
int main() {
  B x;
  return x.b;
}
