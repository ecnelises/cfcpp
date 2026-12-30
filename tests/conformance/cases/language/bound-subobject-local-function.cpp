/* cf-test
purpose = "Keep a member of a returned class object alive until block exit."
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
X make() { return {10, 42}; }
int get() {
  const int &v = make().n;
  return destroyed ? 1 : v;
}
int main() {
  int n = get();
  return n == 42 && destroyed == 1 ? 42 : 2;
}
