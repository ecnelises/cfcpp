/* cf-test
purpose = "Bind a base-class reference to a derived temporary."
clauses = ["class.temporary", "dcl.init.ref"]
mode = "run"
result = 42
*/
int destroyed = 0;
struct X {
  int pad;
  int n;
  ~X() { ++destroyed; }
};
struct D : X {
  int other;
};
const X &v = D{{10, 42}, 11};
int main() { return destroyed ? 1 : v.n; }
