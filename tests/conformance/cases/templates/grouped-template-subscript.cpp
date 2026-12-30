/* cf-test
purpose = "Keep the brackets in the subscript operator name."
clauses = ["temp.fct", "over.sub"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int(operator[])(T n) const { return n; }
};
int main() { return A{}[42]; }
