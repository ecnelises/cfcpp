/* cf-test
purpose = "Reintroduce the protected value with a public using-declaration."
clauses = ["class.access", "namespace.udecl"]
mode = "run"
result = 42
*/
template<int K> struct A {
protected:
  enum E { v = K };
};
using X = A<42>;
struct B : X {
  using X::v;
};
int main() { return B::v; }
