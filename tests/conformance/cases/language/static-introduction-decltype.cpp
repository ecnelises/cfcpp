/* cf-test
purpose = "Resolve the naming class of a decltype qualifier."
clauses = ["namespace.udecl"]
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
Top x;
int main() { return decltype(x)::data; }
