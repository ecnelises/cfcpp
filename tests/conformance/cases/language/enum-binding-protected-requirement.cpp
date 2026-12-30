/* cf-test
purpose = "Treat an inaccessible protected enumerator as an unsatisfied requirement."
clauses = ["class.access", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
template<class T>
concept C = requires { T::v; };
int main() { return !C<A> ? 42 : 0; }
