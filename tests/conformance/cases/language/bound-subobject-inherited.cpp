/* cf-test
purpose = "Select a member inherited through a base conversion."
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
struct D : X {
  int other;
};
const int &v = D{{10, 42}, 11}.n;
int main() { return destroyed ? 1 : v; }
