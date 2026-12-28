/* cf-test
purpose = "Reach a secondary virtual function table inside a shared base through a member pointer and an ordinary call."
clauses = ["class.mi", "class.virtual", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct First {
  int k = 10;
  virtual int f() { return k; }
};
struct Second {
  int n = 3;
  virtual int g() { return n; }
};
struct Joint : First, Second {
  int t = 9;
};
struct Arm : virtual Joint {
  int a = 20;
  int g() override { return n + t + k + a; }
};
struct Holder : virtual Arm {
  int b = 4;
};
using M = int (Arm::*)();
int via(Second *p) { return p->g(); }
int call(Arm &a, M m) { return (a.*m)(); }
int main() {
  Holder x;
  if (via(&x) != 42 || x.f() != 10)
    return 1;
  return call(x, &Arm::g);
}
