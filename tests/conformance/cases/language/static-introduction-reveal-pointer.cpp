/* cf-test
purpose = "Permit a pointer to static data through a public using-declaration."
clauses = ["class.access", "namespace.udecl"]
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
int main() { return *&Top::data; }
