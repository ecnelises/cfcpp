/* cf-test
purpose = "Complete the result before defining a member out of line."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S f();
};
struct S {
  int n;
};
template<class U> S X<U>::f() { return {42}; }
int main() { return X<void>{}.f().n; }
