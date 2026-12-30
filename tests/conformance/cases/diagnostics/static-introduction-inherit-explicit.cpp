/* cf-test
purpose = "Reject a static function call with explicit template arguments across a private base edge."
clauses = ["class.access.base", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static constexpr int g(T i) { return i + 1; }
};
struct Top : private B {};
int main() { return Top::g<int>(41); } // cf-fail
