/* cf-test
purpose = "Reject a member variable template specialization across a private base edge after substituting the naming class."
clauses = ["class.access.base", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static inline T v = T(42);
};
struct Top : private B {};
template<class S> int use() { return S::template v<int>; } // cf-fail
int main() { return use<Top>(); }
