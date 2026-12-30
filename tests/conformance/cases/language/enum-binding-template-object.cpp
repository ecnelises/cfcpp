/* cf-test
purpose = "Select the enumerator through a specialization object."
clauses = ["class.access", "expr.ref"]
mode = "run"
result = 42
*/
template<int K> struct A {
  enum E { v = K };
};
using X = A<42>;
int main() { return X{}.v; }
