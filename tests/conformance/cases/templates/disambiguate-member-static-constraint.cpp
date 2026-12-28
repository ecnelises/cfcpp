/* cf-test
purpose = "Make a non-template qualified static call fail a template-id requirement."
clauses = ["temp.names", "expr.ref", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {
  static int read();
};
template<class T>
concept Valid = requires { T::template read<int>(); };
static_assert(!Valid<A>);
int main() { return 42; }
