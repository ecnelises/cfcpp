/* cf-test
purpose = "Find a public field of a later class in a simple requirement."
clauses = ["temp.dep", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct A {
  int x;
};
int main() { return field<A> ? 42 : 0; }
