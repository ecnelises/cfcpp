/* cf-test
purpose = "Initialize a block static binding once across two calls."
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
int get() {
  static const int &v = X{4, 42}.n;
  return destroyed ? 1 : v;
}
int main() { return get() == 42 ? get() : 2; }
