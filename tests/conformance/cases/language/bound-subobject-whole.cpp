/* cf-test
purpose = "Bind directly to a complete returned object."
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
const X &v = make();
int main() { return destroyed ? 1 : v.n; }
