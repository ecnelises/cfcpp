/* cf-test
purpose = "Select a public enumerator through an object expression."
clauses = ["class.access", "expr.ref"]
mode = "run"
result = 42
*/
struct A {
public:
  enum E { v = 42 };
};
int main() { return A{}.v; }
