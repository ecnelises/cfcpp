/* cf-test
purpose = "Permit a member variable template specialization through a public using-declaration after substituting the naming class."
clauses = ["class.access", "namespace.udecl", "temp.dep.type"]
mode = "run"
result = 42
*/
struct B {
protected:
  template<class T> static inline T v = T(42);
};
struct Top : private B {
public:
  using B::v;
};
template<class S> int use() { return S::template v<int>; }
int main() { return use<Top>(); }
