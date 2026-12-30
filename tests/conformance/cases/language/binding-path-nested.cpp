/* cf-test
purpose = "Preserve the middle of three possible complete objects in a nested conditional."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int x, y;
  D(int v) : x(v), y(v + 1) { ++live; }
  ~D() { --live; }
};
int get() { return 2; }
int main() {
  static auto &&r = get() == 1 ? D(8).x : get() == 2 ? D(41).y : D(4).x;
  if (live != 1)
    return 4;
  return r;
}
