/* cf-test
purpose = "Permit a static function call through an object through a public using-declaration after substituting the naming class."
clauses = ["class.access", "namespace.udecl", "temp.dep.type"]
mode = "run"
result = 42
*/
struct B {
protected:
  static int f(int i) { return i + 1; }
};
struct Top : private B {
public:
  using B::f;
};
template<class S> int use() { return S{}.f(41); }
int main() { return use<Top>(); }
