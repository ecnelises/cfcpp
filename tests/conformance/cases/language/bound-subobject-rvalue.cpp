/* cf-test
purpose = "Preserve the same object for an rvalue reference."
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
int &&v = X{10, 42}.n;
int main() { return destroyed ? 1 : v; }
