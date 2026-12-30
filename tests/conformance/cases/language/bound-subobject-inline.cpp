/* cf-test
purpose = "Preserve a member binding of an inline reference."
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
inline const int &v = X{1, 42}.n;
int main() { return destroyed ? 1 : v; }
