/* cf-test
purpose = "Preserve the owner through two consecutive member selections."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int destroyed = 0;
struct X {
  int pad;
  int n;
  ~X() { ++destroyed; }
};
struct Y {
  int p;
  X x;
};
const int &v = Y{1, {10, 42}}.x.n;
int main() { return destroyed ? 1 : v; }
