/* cf-test
purpose = "A cross-cast from a shared root agrees with a direct conversion to the trailing empty base."
clauses = ["expr.dynamic.cast", "class.mi", "intro.object"]
mode = "run"
result = 42
*/
struct Empty {};
struct Root {
  virtual int f() const { return 21; }
};
struct Prefix {
  virtual int g() const { return 21; }
};
struct First : Empty, virtual Root {};
struct Earlier : virtual Root {
  int n = 7;
};
struct Second : Earlier, Empty {};
struct Third : Prefix, Empty, virtual Root {};
Empty *cross(Root *r) { return dynamic_cast<Empty *>(r); }
int check(Empty *e, Root *r) { return e == cross(r) ? r->f() : 1; }
int main() {
  First x;
  Second y;
  Third z;
  if (check(&x, &x) != 21)
    return 1;
  if (check(&y, &y) != 21)
    return 2;
  return check(&z, &z) + z.g();
}
