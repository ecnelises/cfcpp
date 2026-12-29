/* cf-test
purpose = "Introduce the operators of an empty class."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct Base {};
struct Derived : Base {
  using Base::operator=;
};
int main() { return 42; }
