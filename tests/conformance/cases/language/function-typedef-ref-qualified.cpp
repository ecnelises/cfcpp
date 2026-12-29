/* cf-test
purpose = "Overload and dispatch member functions on the value category of the object."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int L(int) &;
typedef int R(int) &&;
struct A {
  L f;
  R f;
};
int A::f(int n) & { return n + 1; }
int A::f(int n) && { return n + 1; }
int main() {
  A a;
  return A{}.f(a.f(40));
}
