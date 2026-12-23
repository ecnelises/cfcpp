/* cf-test
purpose = "An alias can name a specialization before its explicit definition."
clauses = ["temp.inst","temp.expl.spec"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int a;
};
using B = A<int>;
template <> struct A<int> {
  int b = 42;
};
int main() {
  B x;
  return x.b;
}
