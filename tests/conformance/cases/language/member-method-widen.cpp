/* cf-test
purpose = "A member function pointer converted through the first base still calls the original member."
clauses = ["conv.mem", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct Left {
  int x;
  int add(int n) const { return x + n; }
};
struct Right { int y; };
struct Both : Left, Right {};
using L = int (Left::*)(int) const;
using D = int (Both::*)(int) const;
D extend(L p) { return p; }
int main() {
  Both b{{40}, {1}};
  return (b.*extend(&Left::add))(2);
}
