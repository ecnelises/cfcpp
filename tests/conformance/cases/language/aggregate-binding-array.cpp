/* cf-test
purpose = "Keep two different subobject owners for two explicitly initialized array elements."
clauses = ["dcl.init.aggr"]
mode = "run"
result = 42
*/
int live;
struct D {
  int a, b;
  D(int v) : a(v), b(v + 1) { ++live; }
  ~D() { --live; }
};
struct R {
  const int &x;
};
R a[2] = {{D(22).b}, {D(19).a}};
int main() {
  if (live != 2)
    return 1;
  return a[0].x + a[1].x;
}
