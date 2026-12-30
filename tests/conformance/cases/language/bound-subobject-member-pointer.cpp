/* cf-test
purpose = "Follow a built-in pointer-to-member access."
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
const int &v = X{1, 42}.*p;
int main() { return destroyed ? 1 : v; }
