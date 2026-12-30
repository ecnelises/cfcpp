/* cf-test
purpose = "Use distinct objects in explicitly initialized array elements."
clauses = ["dcl.init.aggr"]
mode = "run"
result = 42
*/
int count;
struct D {
  int v;
  D() : v(++count) {}
  ~D() { --count; }
};
struct R {
  const D &d;
};
R a[3] = {{D{}}, {D{}}, {D{}}};
int main() {
  if (count != 3 || &a[0].d == &a[1].d || a[0].d.v == a[1].d.v)
    return 1;
  return 39 + a[2].d.v;
}
