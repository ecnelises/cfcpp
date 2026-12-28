/* cf-test
purpose = "A shared root with an alternate public path can cross-cast to the arm from which it was privately inherited."
clauses = ["expr.dynamic.cast", "class.mi", "class.access.base"]
mode = "run"
result = 42
*/
struct Root {
  virtual int f() { return 19; }
};
struct Left : private virtual Root {
  Root *expose() { return this; }
  int n = 23;
};
struct Right : virtual Root {};
struct Join : Left, Right {};
Left *to_left(Root *p) { return dynamic_cast<Left *>(p); }
Right *to_right(Root *p) { return dynamic_cast<Right *>(p); }
int main() {
  Join j;
  Root *p = j.expose();
  if (p != static_cast<Root *>(static_cast<Right *>(&j)))
    return 1;
  if (to_right(p) != static_cast<Right *>(&j))
    return 2;
  if (to_left(p) != static_cast<Left *>(&j))
    return 3;
  return to_left(p)->n + p->f();
}
