/* cf-test
purpose = "Bind through a member of a function result object."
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
const int &v = make().n;
int main() { return destroyed ? 1 : v; }
