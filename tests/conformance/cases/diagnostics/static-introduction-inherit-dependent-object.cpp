/* cf-test
purpose = "Reject a static function call through an object across a private base edge after substituting the naming class."
clauses = ["class.access.base", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
public:
  static int f(int i) { return i + 1; }
};
struct Top : private B {};
template<class S> int use() { return S{}.f(41); } // cf-fail
int main() { return use<Top>(); }
