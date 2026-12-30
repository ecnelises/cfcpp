/* cf-test
purpose = "Use the member cv-qualifiers to exclude a conflicting deduction."
clauses = ["over.over", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct A {
  int f(int x) const { return x + 1; }
  char f(char);
};
template<class T, class U> int g(T (U::*p)(T) const) { return (U{}.*p)(41); }
int main() { return g(&A::f); }
