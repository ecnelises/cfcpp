/* cf-test
purpose = "Select a virtual slot through an overriding arm after converting a member pointer to the derived class."
clauses = ["class.mi", "class.virtual", "expr.mptr.oper", "conv.mem"]
mode = "run"
result = 42
*/
struct Root {
  int n = 17;
  virtual int score(int k) const { return n + k; }
};
struct Arm : virtual Root {
  int a = 20;
  int score(int k) const override { return n + a + k; }
};
struct Side : virtual Root {
  int b = 7;
};
struct Final : Side, Arm {
  int x = 5;
};
struct Later : Final {
  int score(int k) const override { return n + a + k - 1; }
};
using Member = int (Arm::*)(int) const;
using Bound = int (Final::*)(int) const;
constexpr Member m = &Arm::score;
constexpr Bound b = m;
int use(Arm &a, Member f) { return (a.*f)(5); }
int use2(Final &a, Bound f) { return (a.*f)(5); }
int main() {
  Final x;
  Later y;
  Member local = &Arm::score;
  if (!m || !b || !local || !static_cast<Bound>(local))
    return 1;
  if (use(x, m) != 42 || use2(x, b) != 42 || use2(x, local) != 42)
    return 2;
  if (use(y, m) != 41 || use2(y, local) != 41 || use2(y, b) != 41)
    return 3;
  return use(x, local);
}
