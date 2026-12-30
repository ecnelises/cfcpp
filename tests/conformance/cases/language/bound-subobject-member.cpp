/* cf-test
purpose = "Preserve a temporary when the reference denotes its second member."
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
const int &v = X{10, 42}.n;
int main() { return destroyed ? 1 : v; }
