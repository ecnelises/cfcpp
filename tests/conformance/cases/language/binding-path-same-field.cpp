/* cf-test
purpose = "Keep a common projection of distinct objects on the folded path."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int x;
  D(int x) : x(x) { ++live; }
  ~D() { --live; }
};
bool test() { return true; }
const int &ref = test() ? D(42).x : D(7).x;
int main() { return live == 1 ? ref : 1; }
