/* cf-test
purpose = "Reject a static function call with explicit template arguments across a private base edge after substituting the naming class."
clauses = ["class.access.base", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static constexpr int g(T i) { return i + 1; }
};
struct Top : private B {};
template<class S> int use() { return S::template g<int>(41); } // cf-fail
int main() { return use<Top>(); }
