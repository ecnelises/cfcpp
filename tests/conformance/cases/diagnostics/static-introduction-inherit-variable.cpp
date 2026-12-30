/* cf-test
purpose = "Reject a member variable template specialization across a private base edge."
clauses = ["class.access.base", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static inline T v = T(42);
};
struct Top : private B {};
int main() { return Top::v<int>; } // cf-fail
