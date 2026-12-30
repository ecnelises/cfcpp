/* cf-test
purpose = "Define an opaque enum hidden by a data member."
clauses = ["dcl.enum", "basic.lookup.elab"]
mode = "run"
result = 42
*/
struct A {
  enum E : int;
  int E;
};
enum A::E : int { v = 42 };
int main() {
  enum A::E e = A::v;
  return int(e);
}
