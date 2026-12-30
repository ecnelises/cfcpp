/* cf-test
purpose = "Read common static data through the accessible diamond path."
clauses = ["class.access.base", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  static int f() { return 42; }
  static inline int data = 42;
};
struct Hidden : private Base {};
struct Visible : Base {};
struct D : Hidden, Visible {};
int main() { return D::data; }
