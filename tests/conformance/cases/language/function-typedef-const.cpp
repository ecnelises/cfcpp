/* cf-test
purpose = "Match a const member function defined out of line."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int) const;
struct S {
  F f;
};
int S::f(int n) const { return n; }
int main() { return S{}.f(42); }
