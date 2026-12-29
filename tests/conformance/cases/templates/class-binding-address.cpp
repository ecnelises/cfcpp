/* cf-test
purpose = "Taking the address of a qualified non-static member forms a pointer to member."
clauses = ["dcl.fct.default", "expr.unary.op"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T n;
  int f(int k = sizeof(&X::n)) { return k == sizeof(T X::*) ? 42 : 1; }
};
int main() { return X<int>{}.f(); }
