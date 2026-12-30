/* cf-test
purpose = "Match a fixed class with an overloaded member name."
clauses = ["over.over", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct A {
  int f(int x) const { return x + 1; }
  int f(char) const;
};
template<class T> int g(T (A::*p)(T) const) { return (A{}.*p)(41); }
int main() { return g(&A::f); }
