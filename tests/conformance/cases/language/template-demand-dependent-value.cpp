/* cf-test
purpose = "Use a renamed non-type parameter whose type depends on the first parameter."
clauses = ["temp.inst","temp.param"]
mode = "run"
result = 42
*/
template <class T, T N> struct A;
using B = A<int, 42>;
template <class U, U M> struct A {
  U n = M;
};
int main() {
  B b;
  return b.n;
}
