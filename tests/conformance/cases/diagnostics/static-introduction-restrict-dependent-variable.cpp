/* cf-test
purpose = "Reject a member variable template specialization hidden behind a private using-declaration after substituting the naming class."
clauses = ["class.access.spec", "namespace.udecl", "temp.dep.type"]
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
template<class S> int use() { return S::template v<int>; } // cf-fail
int main() { return use<Top>(); }
