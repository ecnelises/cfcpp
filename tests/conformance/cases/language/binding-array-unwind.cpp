/* cf-test
purpose = "A throwing array element copy destroys only the completed prefix in reverse construction order."
clauses = ["dcl.struct.bind", "except.ctor", "class.dtor"]
mode = "run"
result = 42
*/
int log;
struct Item {
  int n;
  Item(int x) : n(x) {}
  Item(const Item &from) : n(from.n) {
    if (n == 3)
      throw n;
  }
  ~Item() { log = log * 10 + n; }
};
int main() {
  Item items[] = {1, 2, 3, 4};
  try {
    auto [a, b, c, d] = items;
  } catch (int n) {
    return n == 3 && log == 21 ? 42 : 1;
  }
  return 2;
}
