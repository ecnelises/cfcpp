/* cf-test
purpose = "Destroy all array elements once at block exit."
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
struct Y {
  X x[2];
};
int get() {
  const int &v = Y{{{1, 20}, {2, 42}}}.x[1].n;
  return destroyed ? 1 : v;
}
int main() {
  int n = get();
  return n == 42 && destroyed == 2 ? 42 : 2;
}
