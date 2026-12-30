/* cf-test
purpose = "Follow the selected subobject for an aggregate reference element."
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
bool choose() { return false; }
R r{choose() ? D(17).a : D(41).b};
int main() {
  if (live != 1)
    return 1;
  return r.x;
}
