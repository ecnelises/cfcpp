/* cf-test
purpose = "Reject a static data member selected through an object hidden behind a private using-declaration."
clauses = ["class.access.spec", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static inline int data = 42;
};
struct Top : public B {
private:
  using B::data;
};
int main() { return Top{}.data; } // cf-fail
