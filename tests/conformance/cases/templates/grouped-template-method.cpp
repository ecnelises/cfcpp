/* cf-test
purpose = "Parse a cv-qualified member function template after the closing parentheses."
clauses = ["temp.fct", "temp.mem"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int(f)(T x) const { return x; }
};
int main() { return A{}.f(42); }
