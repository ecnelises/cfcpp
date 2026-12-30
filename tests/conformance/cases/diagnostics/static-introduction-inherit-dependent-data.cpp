/* cf-test
purpose = "Reject a static data read across a private base edge after substituting the naming class."
clauses = ["class.access.base", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static inline int data = 42;
};
struct Top : private B {};
template<class S> int use() { return S::data; } // cf-fail
int main() { return use<Top>(); }
