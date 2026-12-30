/* cf-test
purpose = "An unnamed constructor template parameter is distinct from a variable template."
clauses = ["temp.fct", "class.ctor"]
mode = "run"
result = 42
*/
struct A {
  int x;
  template<class T> A(T) : x(42) {}
};
int main() { return A{1}.x; }
