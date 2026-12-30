/* cf-test
purpose = "Retain a qualified type before a parenthesized function declarator."
clauses = ["class.qual", "dcl.fct"]
mode = "run"
result = 42
*/
struct A {
  using T = int;
};
A::T(f)() { return 42; }
int main() { return f(); }
