/* cf-test
purpose = "Permit a deduced static member function template call through a public using-declaration."
clauses = ["class.access", "namespace.udecl"]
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
int main() { return Top::g(41); }
