/* cf-test
purpose = "A shared and an ordinary subobject of one type have different addresses and both participate in cross-casts."
clauses = ["expr.dynamic.cast", "class.mi"]
mode = "run"
result = 42
*/
struct Root {
  int n = 17;
  virtual int f() { return n; }
};
struct Shared : virtual Root {
  int x = 8;
};
struct PrivateCopy : Root {
  int y = 25;
};
struct Extra {
  virtual int g() { return 21; }
};
struct Object : PrivateCopy, virtual Shared, Extra {};
int inspect(Root *p, Root *q, Extra *r) {
  if (dynamic_cast<Root *>(r))
    return 1;
  auto s = dynamic_cast<Shared *>(p);
  auto c = dynamic_cast<PrivateCopy *>(q);
  if (!s || !c || static_cast<Root *>(s) != q || static_cast<Root *>(c) != p)
    return 2;
  return s->n + c->y;
}
int main() {
  Object o;
  return inspect(static_cast<PrivateCopy *>(&o), static_cast<Shared *>(&o), &o);
}
