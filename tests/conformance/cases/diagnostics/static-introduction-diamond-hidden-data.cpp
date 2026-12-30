/* cf-test
purpose = "Reject a static data member with no accessible base path."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
  static int f() { return 42; }
  static inline int data = 42;
};
struct Hidden : private Base {};
struct Visible : private Base {};
struct D : Hidden, Visible {};
int main() { return D::data; } // cf-fail
