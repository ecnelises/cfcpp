/* cf-test
purpose = "Reject a member variable template specialization hidden behind a private using-declaration."
clauses = ["class.access.spec", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static inline T v = T(42);
};
struct Top : public B {
private:
  using B::v;
};
int main() { return Top::v<int>; } // cf-fail
