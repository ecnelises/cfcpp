/* cf-test
purpose = "Reject a deduced static member function template call across a private base edge."
clauses = ["class.access.base", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static constexpr int g(T i) { return i + 1; }
};
struct Top : private B {};
int main() { return Top::g(41); } // cf-fail
