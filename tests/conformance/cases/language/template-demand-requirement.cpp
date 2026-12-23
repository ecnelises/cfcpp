/* cf-test
purpose = "A simple type requirement does not require a class definition."
clauses = ["temp.inst","expr.prim.req.type"]
mode = "run"
result = 42
*/
template <class T> struct A {
  static_assert(sizeof(T) > 8);
};
template <class T>
concept C = requires { typename A<T>; };
static_assert(C<int>);
int main() { return 42; }
