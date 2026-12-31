/* cf-test
purpose = "A failed requirement disables only its constrained overload."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
int f(T t)
  requires requires { T::go(t); }
{
  return T::go(t);
}
int f(...) { return 42; }
struct A {};
int main() { return f(A{}); }
