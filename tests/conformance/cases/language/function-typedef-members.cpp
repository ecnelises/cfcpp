/* cf-test
purpose = "Define both class members introduced by a single declaration."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
typedef int F(int);
struct S {
  F f, g;
};
int S::f(int n) { return n + 1; }
int S::g(int n) { return n + 1; }
int main() {
  S s;
  return s.g(s.f(40));
}
