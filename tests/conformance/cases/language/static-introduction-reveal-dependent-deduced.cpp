/* cf-test
purpose = "Permit a deduced static member function template call through a public using-declaration after substituting the naming class."
clauses = ["class.access", "namespace.udecl", "temp.dep.type"]
mode = "run"
result = 42
*/
struct B {
protected:
  template<class T> static constexpr int g(T i) { return i + 1; }
};
struct Top : private B {
public:
  using B::g;
};
template<class S> int use() { return S::g(41); }
int main() { return use<Top>(); }
