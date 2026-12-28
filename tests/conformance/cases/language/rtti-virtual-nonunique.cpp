/* cf-test
purpose = "Count objects independently of paths when two non-virtual subobjects share the same virtual root."
clauses = ["expr.dynamic.cast", "class.mi"]
mode = "run"
result = 42
*/
struct R {
  virtual int f() { return 11; }
};
struct Side : virtual R {
  int n = 31;
};
struct Left : Side {};
struct Right : Side {};
struct Multi : Left, Right {};
int test(R *r, Left *p, Right *q) {
  if (dynamic_cast<Side *>(r) != nullptr)
    return 1;
  if (dynamic_cast<Left *>(r) != p || dynamic_cast<Right *>(r) != q)
    return 2;
  if (dynamic_cast<Multi *>(r) != dynamic_cast<Multi *>(q))
    return 3;
  return dynamic_cast<Left &>(*r).n + r->f();
}
int main() {
  Multi d;
  return test(&d, &d, &d);
}
