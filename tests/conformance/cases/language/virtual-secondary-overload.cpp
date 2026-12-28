/* cf-test
purpose = "Dispatch overloaded methods and a common override through distinct secondary bases, qualified calls and converted member pointers."
clauses = ["class.virtual", "expr.call", "expr.mptr.oper", "conv.mem", "expr.const"]
mode = "run"
result = 42
*/
struct Left {
  int step(short) const;
  virtual constexpr int sum(int) const { return 1; }
  virtual constexpr int step(int) const { return 2; }
  virtual constexpr int sum(char) const { return 3; }
};
struct Side { virtual constexpr int get(int) const = 0; };
struct Other { virtual constexpr int get(int) const = 0; };
struct Value : Left, Side, Other {
  int n = 20;
  constexpr int get(int) const override;
  constexpr int step(int x) const override { return n + x; }
  constexpr int sum(int x) const override { return n + x + 1; }
  constexpr int sum(char x) const override { return n - x; }
  virtual constexpr int sum(long long x) const { return n + int(x) + 2; }
};
constexpr int Value::get(int x) const { return n + x; }
struct More : Value {
  constexpr int get(int x) const override { return n + 2 * x; }
};
using Member = int (Value::*)(int) const;
constexpr Member direct = &Value::get;
constexpr Member converted = &Other::get;
constexpr int check(const Left &l, const Side &s, const Other &o, const Value &v) {
  if (l.step(5) != 25 || l.sum(5) != 26 || l.sum(char(5)) != 15) return 1;
  if (v.sum(5LL) != 27 || s.get(2) != 24 || o.get(3) != 26) return 2;
  if (v.get(4) != 28 || v.Value::get(4) != 24) return 3;
  if ((v.*converted)(6) != 32) return 4;
  return (v.*direct)(11);
}
constexpr int test() {
  More m;
  return check(m, m, m, m);
}
static_assert(test() == 42);
constinit More obj;
int main() { return check(obj, obj, obj, obj); }
