/* cf-test
purpose = "Apply the distinct secondary base displacements in a structural argument containing a method and a data member pointer."
clauses = ["temp.arg.nontype", "conv.mem", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct Left {
  int x;
  int add(int n) const { return x + n; }
};
struct Right {
  int y;
  int mul(int n) const { return y * n; }
};
struct Pair : Left, Right {
  int z;
};
using Fn = int (Pair::*)(int) const;
using Data = int Pair::*;
struct Slot {
  Fn fn;
  Data field;
  int bias;
};
template<Slot S> int apply(const Pair &p) {
  return (p.*S.fn)(p.*S.field) + S.bias;
}
int main() {
  Pair p{{20}, {2}, 1};
  if (apply<Slot{static_cast<Fn>(&Left::add), static_cast<Data>(&Right::y),
                 20}>(p) != 42)
    return 1;
  return apply<Slot{static_cast<Fn>(&Right::mul), static_cast<Data>(&Left::x),
                    2}>(p);
}
