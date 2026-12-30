/* cf-test
purpose = "Find the hidden scoped enumeration in both type and value contexts."
clauses = ["dcl.type.elab", "basic.lookup.elab"]
mode = "run"
result = 42
*/
struct A {
  enum class E { v = 42 };
  int E;
};
int main() {
  enum A::E e = A::E::v;
  return int(e);
}
