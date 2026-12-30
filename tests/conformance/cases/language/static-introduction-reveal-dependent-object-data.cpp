/* cf-test
purpose = "Permit a static data member selected through an object through a public using-declaration after substituting the naming class."
clauses = ["class.access", "namespace.udecl", "temp.dep.type"]
mode = "run"
result = 42
*/
struct B {
protected:
  static inline int data = 42;
};
struct Top : private B {
public:
  using B::data;
};
template<class S> int use() { return S{}.data; }
int main() { return use<Top>(); }
