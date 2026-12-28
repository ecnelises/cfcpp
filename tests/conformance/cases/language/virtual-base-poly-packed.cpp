/* cf-test
purpose = "Dispatch through a polymorphic virtual base of each element of a packed derived array."
clauses = ["class.mi", "class.virtual", "basic.align"]
mode = "run"
result = 42
*/
struct Root {
  int n = 20;
  virtual int f() { return n; }
};
#pragma pack(push, 1)
struct Arm : virtual Root {
  char c;
  Arm() : c(22) {}
  int f() override { return n + c; }
};
struct Outer : Arm {
  char extra = 12;
};
#pragma pack(pop)
int via(Root *p) { return p->f(); }
int via_arm(Arm *p) { return p->f(); }
int main() {
  Outer o[2];
  o[0].n = 7;
  if (via(o) != 29 || via_arm(&o[1]) != 42)
    return 1;
  return via(o + 1);
}
