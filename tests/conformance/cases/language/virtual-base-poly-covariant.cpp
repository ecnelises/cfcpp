/* cf-test
purpose = "Preserve each static covariant return type, its null pointer and its adjustment through an inherited virtual table."
clauses = ["class.mi", "class.virtual", "conv.ptr"]
mode = "run"
result = 42
*/
struct Root {
  int n = 17;
  virtual Root *self(bool b) { return b ? this : nullptr; }
};
struct Arm : virtual Root {
  int a = 20;
  Arm *self(bool b) override { return b ? this : nullptr; }
};
struct Side : virtual Root {
  int s = 9;
};
struct Final : Side, Arm {
  int f = 5;
  Final *self(bool b) override { return b ? this : nullptr; }
};
struct More : Final {
  int extra = 1;
};
Root *from_base(Root *p, bool b) { return p->self(b); }
Arm *from_arm(Arm *p, bool b) { return p->self(b); }
Final *from_final(Final *p, bool b) { return p->self(b); }
int main() {
  More v;
  if (from_base(&v, true) != static_cast<Root *>(&v) || from_base(&v, false))
    return 1;
  if (from_arm(&v, true) != static_cast<Arm *>(&v) || from_arm(&v, false))
    return 2;
  if (from_final(&v, true) != static_cast<Final *>(&v) || from_final(&v, false))
    return 3;
  return from_base(&v, true)->n + from_arm(&v, true)->a +
         from_final(&v, true)->f;
}
