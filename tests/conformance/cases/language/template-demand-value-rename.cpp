/* cf-test
purpose = "Rebind type and non-type parameters when their names change."
clauses = ["temp.inst","temp.param"]
mode = "run"
result = 42
*/
template <class T, int N> struct A;
using B = A<int, 42>;
template <class U, int M> struct A {
  U value = M;
};
int main() {
  B b;
  return b.value;
}
