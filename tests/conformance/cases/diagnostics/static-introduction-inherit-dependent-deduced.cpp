/* cf-test
purpose = "Reject a deduced static member function template call across a private base edge after substituting the naming class."
clauses = ["class.access.base", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static constexpr int g(T i) { return i + 1; }
};
struct Top : private B {};
template<class S> int use() { return S::g(41); } // cf-fail
int main() { return use<Top>(); }
