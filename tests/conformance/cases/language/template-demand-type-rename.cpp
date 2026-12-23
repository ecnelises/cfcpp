/* cf-test
purpose = "Rebind a forward declaration whose type parameter was renamed."
clauses = ["temp.inst","temp.param"]
mode = "run"
result = 42
*/
template <class T> struct A;
using B = A<int>;
template <class U> struct A {
  U x;
};
int main() {
  B b{42};
  return b.x;
}
