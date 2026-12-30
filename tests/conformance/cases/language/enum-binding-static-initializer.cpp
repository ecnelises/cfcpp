/* cf-test
purpose = "Use a private enumerator in an out-of-class static member initializer."
clauses = ["class.access", "class.static.data"]
mode = "run"
result = 42
*/
struct A {
private:
  enum E { v = 42 };

public:
  static int x;
};
int A::x = A::v;
int main() { return A::x; }
