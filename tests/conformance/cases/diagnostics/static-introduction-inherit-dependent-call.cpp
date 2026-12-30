/* cf-test
purpose = "Reject a static function call across a private base edge after substituting the naming class."
clauses = ["class.access.base", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : private B {};
template<class S> int use() { return S::f(41); } // cf-fail
int main() { return use<Top>(); }
