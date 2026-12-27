/* cf-test
purpose = "Virtual dispatch on the second element of a packed array uses its own table."
clauses = ["class.virtual", "expr.call", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct A {
  char c = 2;
  virtual int f() { return c; }
};
struct B : A {
  int n = 40;
  int f() override { return n + c; }
};
#pragma pack(pop)
int main() {
  B objects[2];
  A *a = &objects[1];
  return a->f();
}
