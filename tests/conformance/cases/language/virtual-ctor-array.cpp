/* cf-test
purpose = "Construct the virtual base once for each complete array element."
clauses = ["class.mi", "class.base.init", "dcl.init"]
mode = "run"
result = 42
*/
int started;
struct Root {
  int v;
  Root(int n) : v(n) { ++started; }
};
struct Arm : virtual Root {
  int x;
  Arm() : Root(13), x(v) {}
};
struct Top : Arm {
  int pad[4]{};
  Top() : Root(8) {}
};
int main() {
  Arm a[2];
  Top t[2];
  if (started != 4)
    return 1;
  return a[0].x + a[1].x + t[0].x + t[1].x;
}
