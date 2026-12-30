/* cf-test
purpose = "Satisfy a requirement on an instantiated enumerator."
clauses = ["class.access", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
template<int K> struct A {
  enum E { v = K };
};
using X = A<42>;
template<class T>
concept C = requires { T::v; };
int main() { return C<X> ? 42 : 0; }
