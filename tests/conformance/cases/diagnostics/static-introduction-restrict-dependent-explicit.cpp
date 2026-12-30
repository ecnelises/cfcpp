/* cf-test
purpose = "Reject a static function call with explicit template arguments hidden behind a private using-declaration after substituting the naming class."
clauses = ["class.access.spec", "namespace.udecl", "temp.dep.type"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  template<class T> static constexpr int g(T i) { return i + 1; }
};
struct Top : public B {
private:
  using B::g;
};
template<class S> int use() { return S::template g<int>(41); } // cf-fail
int main() { return use<Top>(); }
