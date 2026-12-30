/* cf-test
purpose = "Look past a member function hiding the enum."
clauses = ["dcl.type.elab", "basic.lookup.elab"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
  static int E();
};
enum A::E e = A::v;
int main() { return int(e); }
