/* cf-test
purpose = "Find a protected enumerator in the instantiated base."
clauses = ["class.access", "class.access.base"]
mode = "run"
result = 42
*/
template<int K> struct A {
protected:
  enum E { v = K };
};
using X = A<42>;
struct B : X {
  static int f() { return v; }
};
int main() { return B::f(); }
