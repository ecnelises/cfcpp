/* cf-test
purpose = "Follow a member inside an array of class subobjects."
clauses = ["class.temporary", "expr.sub"]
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
  X x[2];
};
const int &v = Y{{{1, 20}, {2, 42}}}.x[1].n;
int main() { return destroyed ? 1 : v; }
