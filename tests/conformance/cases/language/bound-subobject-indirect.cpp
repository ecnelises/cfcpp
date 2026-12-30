/* cf-test
purpose = "Bind through a member of an indirectly called function's result."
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
X make() { return {11, 42}; }
auto p = make;
const int &v = p().n;
int main() { return destroyed ? 1 : v; }
