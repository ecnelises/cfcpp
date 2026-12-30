/* cf-test
purpose = "Permit a member variable template specialization through a public using-declaration."
clauses = ["class.access", "namespace.udecl"]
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
int main() { return Top::v<int>; }
