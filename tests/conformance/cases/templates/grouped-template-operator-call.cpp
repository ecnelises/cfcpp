/* cf-test
purpose = "Keep the first empty pair of parentheses in the function call operator name."
clauses = ["temp.fct", "over.call"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int(operator())(T x) { return x; }
};
int main() { return A{}(42); }
