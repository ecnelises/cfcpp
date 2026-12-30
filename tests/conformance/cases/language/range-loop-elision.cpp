/* cf-test
purpose = "A prvalue endpoint does not require a copy of the iterator."
clauses = ["stmt.ranged", "dcl.init"]
mode = "run"
result = 42
*/
int copied = 0;
struct Iter {
  int i;
  Iter(int n) : i(n) {}
  Iter(const Iter &x) : i(x.i) { ++copied; }
  int operator*() const { return i; }
  void operator++() { ++i; }
};
bool operator!=(const Iter &x, const Iter &y) { return x.i != y.i; }
struct R {
  Iter first{20}, last{22};
  Iter begin() { return Iter(20); }
  Iter end() { return Iter(22); }
};
int main() {
  R r;
  int sum = 0;
  for (int x : r)
    sum += x;
  return sum == 41 && copied == 0 && r.first.i == 20 ? 42 : 1;
}
