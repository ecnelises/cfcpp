/* cf-test
purpose = "Reject a static data member selected through an object across a private base edge."
clauses = ["class.access.base", "namespace.udecl"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
public:
  static inline int data = 42;
};
struct Top : private B {};
int main() { return Top{}.data; } // cf-fail
