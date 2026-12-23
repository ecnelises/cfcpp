/* cf-test
purpose = "Prefer a function declaration for a parenthesized parameter identifier"
clauses = ["dcl.ambig.res","dcl.fct"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int n;
};
struct B {
  int n;
};
B f(A a) { return {a.n}; }
int main() {
  int arg = 1;
  B f(A(arg));
  return f(A{42}).n;
}
