/* cf-test
purpose = "Keep an automatic object only to the end of the reference's block."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int x, y;
  D(int x) : x(x), y(x + 1) { ++live; }
  ~D() { --live; }
};
int main() {
  bool test = true;
  int a;
  {
    const int &r = test ? D(42).x : D(1).y;
    if (live != 1)
      return 5;
    a = r;
  }
  return live == 0 ? a : 6;
}
