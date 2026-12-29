/* cf-test
purpose = "Preserve member qualifiers across a declarator list."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
struct A {
  typedef int F(int) const;
  F f, g;
};
int A::f(int n) const { return n + 1; }
int A::g(int n) const { return n + 1; }
int main() {
  A a;
  return a.f(a.g(40));
}
