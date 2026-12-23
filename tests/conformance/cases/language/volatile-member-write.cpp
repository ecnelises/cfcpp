/* cf-test
purpose = "Store into a volatile subobject of the calling object"
clauses = ["class.mfct","dcl.type.cv","expr.prim.this"]
mode = "run"
result = 42
*/
struct S {
  int x;
  void put(int n) volatile { x = n; }
};
int main() {
  volatile S s{0};
  s.put(42);
  return s.x;
}
