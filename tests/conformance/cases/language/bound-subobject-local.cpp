/* cf-test
purpose = "Keep the complete temporary until the reference leaves its block."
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
  const int &v = X{10, 42}.n;
  return destroyed ? 1 : v;
}
int main() {
  int n = get();
  return n == 42 && destroyed == 1 ? 42 : 2;
}
