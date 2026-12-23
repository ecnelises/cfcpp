/* cf-test
purpose = "Using an alias as a base class instantiates the base."
clauses = ["temp.inst","class.derived"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T f() { return 42; }
};
using B = A<int>;
struct C : B {};
int main() {
  C x;
  return x.f();
}
