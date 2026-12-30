/* cf-test
purpose = "Treat a private field as a failed requirement."
clauses = ["temp.dep", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
class A {
  int x;
};
int main() { return !field<A> ? 42 : 0; }
