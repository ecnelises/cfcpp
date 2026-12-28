/* cf-test
purpose = "Two different virtual bases with repeated non-virtual roots keep their own downcast and cross-cast paths."
clauses = ["expr.dynamic.cast", "class.mi"]
mode = "run"
result = 42
*/
struct Root {
  int n = 17;
  virtual int first() const { return n; }
};
struct Second {
  int b = 20;
  virtual int second() const { return b; }
};
struct One : Root {};
struct Two : Root {};
struct Other : Second {};
struct H : virtual One, virtual Two, Other {};
int check(H &h, Root *r, Root *s, Second *q) {
  if (dynamic_cast<Root *>(q) != nullptr)
    return 1;
  if (dynamic_cast<H *>(r) != &h || dynamic_cast<H *>(s) != &h)
    return 2;
  if (dynamic_cast<One *>(s) != static_cast<One *>(&h) ||
      dynamic_cast<Two *>(r) != static_cast<Two *>(&h))
    return 3;
  return dynamic_cast<Other &>(*r).b + dynamic_cast<One &>(*s).n + 5;
}
int main() {
  H h;
  return check(h, static_cast<One *>(&h), static_cast<Two *>(&h), &h);
}
