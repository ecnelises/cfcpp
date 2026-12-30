/* cf-test
purpose = "Reject a static function call through an object hidden behind a private using-declaration after substituting the naming class."
clauses = ["class.access.spec", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static int f(int i) { return i + 1; }
};
struct Top : public B {
private:
  using B::f;
};
template<class S> int use() { return S{}.f(41); } // cf-fail
int main() { return use<Top>(); }
