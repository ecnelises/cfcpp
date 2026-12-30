/* cf-test
purpose = "Initialize the hidden iterator from a prvalue with a deleted copy constructor."
clauses = ["stmt.ranged", "dcl.init"]
mode = "run"
result = 42
*/
int copied = 0;
struct Iter {
  int i;
  Iter(int n) : i(n) {}
  Iter(const Iter &x) = delete;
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
