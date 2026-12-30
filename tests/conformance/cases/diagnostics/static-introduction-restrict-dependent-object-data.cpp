/* cf-test
purpose = "Reject a static data member selected through an object hidden behind a private using-declaration after substituting the naming class."
clauses = ["class.access.spec", "namespace.udecl", "temp.dep.type"]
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
template<class S> int use() { return S{}.data; } // cf-fail
int main() { return use<Top>(); }
