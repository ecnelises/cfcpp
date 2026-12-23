/* cf-test
purpose = "Filter out explicit object candidates for a pointer to member function"
clauses = ["dcl.fct","over.over"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this S &a) { return 42; }
  int f() && { return 0; }
};
int main() {
  int (S::*p)() && = &S::f;
  return (S{}.*p)() + 42;
}
