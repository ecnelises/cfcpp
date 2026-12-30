/* cf-test
purpose = "Follow a data member pointer when scheduling block cleanup."
clauses = ["class.temporary", "expr.mptr.oper"]
mode = "run"
result = 42
*/
int destroyed = 0;
struct X {
  int pad;
  int n;
  ~X() { ++destroyed; }
};
constexpr int X::*p = &X::n;
int get() {
  const int &v = X{1, 42}.*p;
  return destroyed ? 1 : v;
}
int main() {
  int n = get();
  return n == 42 && destroyed == 1 ? 42 : 2;
}
