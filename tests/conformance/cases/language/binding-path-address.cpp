/* cf-test
purpose = "Construct the owner in place so a self pointer still denotes the bound subobject."
clauses = ["stmt.dcl"]
mode = "run"
result = 42
*/
int live;
struct X {
  int a;
  const X *self;
  X(int v) : a(v), self(this) { ++live; }
  ~X() { --live; }
};
struct Pair {
  X first, second;
};
const X &get(int pick) {
  static const X &r = pick ? Pair{{42}, {0}}.first : Pair{{0}, {17}}.second;
  return r;
}
int main() {
  const X &x = get(1);
  if (live != 2 || x.self != &x || &x != &get(0))
    return 1;
  return x.a;
}
