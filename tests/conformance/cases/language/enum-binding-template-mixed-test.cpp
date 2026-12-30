/* cf-test
purpose = "Retain access during requirement substitution for a template with methods."
clauses = ["class.access", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
template<int K> struct A {
  static int f() { return K; }

private:
  enum E { v = K };
};
using X = A<42>;
template<class T>
concept C = requires { T::v; };
int main() { return !C<X> ? 42 : 0; }
