/* cf-test
purpose = "Omit an inherited virtual base call and its arguments in a base initializer."
clauses = ["class.inhctor.init", "class.base.init"]
mode = "run"
result = 42
*/
int calls;
int next() {
  ++calls;
  return 1;
}
struct V {
  int n;
  V(int i) : n(i) {}
};
struct Mid : virtual V {
  using V::V;
  int x = 2;
};
struct Last : Mid {
  Last() : V(40), Mid(next()) {}
};
int main() {
  Last d;
  return calls ? 1 : d.x + d.n;
}
