/* cf-test
purpose = "Satisfy a simple requirement on a public enumerator."
clauses = ["class.access", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
struct A {
public:
  enum E { v = 42 };
};
template<class T>
concept C = requires { T::v; };
int main() { return C<A> ? 42 : 0; }
