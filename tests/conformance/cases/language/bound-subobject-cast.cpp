/* cf-test
purpose = "Follow a glvalue cast when the original object is still the temporary."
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
const int &v = static_cast<X &&>(X{10, 42}).n;
int main() { return destroyed ? 1 : v; }
