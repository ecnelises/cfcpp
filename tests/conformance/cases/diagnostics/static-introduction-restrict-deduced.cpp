/* cf-test
purpose = "Reject a deduced static member function template call hidden behind a private using-declaration."
clauses = ["class.access.spec", "namespace.udecl"]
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
int main() { return Top::g(41); } // cf-fail
