/* cf-test
purpose = "Complete default argument temporaries at the end of each element initialization."
clauses = ["dcl.struct.bind", "class.temporary", "class.copy.ctor"]
mode = "run"
result = 42
*/
int live, peak;
struct Marker {
  Marker() { if (++live > peak) peak = live; }
  ~Marker() { --live; }
};
struct Item {
  int n;
  Item(int x) : n(x) {}
  Item(const Item &from, Marker = {}) : n(from.n + live) {}
};
int main() {
  Item in[] = {19, 21};
  auto [a, b] = in;
  return live == 0 && peak == 1 ? a.n + b.n : 0;
}
