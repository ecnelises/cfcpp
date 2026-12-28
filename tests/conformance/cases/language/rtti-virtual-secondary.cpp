/* cf-test
purpose = "A secondary vfptr inside a virtual base finds an enclosing arm and an unrelated non-polymorphic public base."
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
struct Both : Root, Second {
  int d = 5;
};
struct Arm : virtual Both {
  Arm() {}
  int a = 5;
  int second() const override { return b + a; }
};
struct Tag {
  int t = 5;
};
struct Holder : virtual Arm, Tag {
  int h = 6;
};
int test(Holder *obj, Root *r, Second *s) {
  if (dynamic_cast<void *>(s) != obj || dynamic_cast<void *>(r) != obj)
    return 1;
  if (dynamic_cast<Holder *>(s) != obj ||
      dynamic_cast<Tag *>(s) != static_cast<Tag *>(obj))
    return 2;
  if (dynamic_cast<Root *>(s) != r || dynamic_cast<Second *>(r) != s)
    return 3;
  if (dynamic_cast<Arm *>(r) != static_cast<Arm *>(obj))
    return 4;
  return dynamic_cast<Tag &>(*s).t + s->b + r->n;
}
int main() {
  Holder h;
  return test(&h, &h, &h);
}
