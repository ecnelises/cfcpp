/* cf-test
purpose = "Treat absence of a field as substitution failure."
clauses = ["temp.dep", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct A {
  int y;
};
int main() { return !field<A> ? 42 : 0; }
