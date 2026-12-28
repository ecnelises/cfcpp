/* cf-test
purpose = "Forward the receiver, hidden class result, and stack arguments of a virtual call through a secondary base, including a pointer to member."
clauses = ["class.virtual", "expr.call", "expr.mptr.oper", "expr.const"]
mode = "run"
result = 42
*/
struct Record { long long first, second; };
struct Left {
  virtual constexpr int get() const { return 1; }
};
struct Right {
  int bias = 2;
  virtual constexpr int check() const { return bias; }
  virtual constexpr Record pair(int, long long, int, int) const = 0;
  virtual constexpr void set(int) = 0;
};
struct Both : Left, Right {
  int n = 25;
  constexpr int get() const override { return n; }
  constexpr Record pair(int a, long long b, int c, int d) const override {
    return {n + a + b, n + bias + c - d};
  }
  constexpr void set(int v) override { n = v; }
};

constexpr int apply(Left &left, Right &right) {
  if (right.check() != 2) return 1;
  auto member = &Right::pair;
  auto r = (right.*member)(11, 6, 19, 4);
  if (r.first != 42 || r.second != 42) return 2;
  right.set(40);
  r = right.pair(9, -7, 12, 12);
  if (r.first != 42 || r.second != 42) return 3;
  return left.get() + right.check();
}
constexpr int test() {
  Both b;
  return apply(b, b);
}
static_assert(test() == 42);
constinit Both obj;
int main() { return apply(obj, obj); }
