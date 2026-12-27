/* cf-test
purpose = "An adjusted member function pointer addresses a packed base subobject."
clauses = ["conv.mem", "expr.mptr.oper", "cpp.pragma"]
mode = "run"
result = 42
*/
struct A {
  int n = 42;
  int f() { return n; }
};
struct Tag { char tag; };
#pragma pack(push, 1)
struct B : Tag, A {};
#pragma pack(pop)
int main() {
  B object;
  int (B::*p)() = &A::f;
  return (object.*p)();
}
