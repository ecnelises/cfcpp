/* cf-test
purpose = "Copy the iterator and sentinel returned by const reference."
clauses = ["stmt.ranged", "class.copy.ctor"]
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
  const Iter &begin() { return first; }
  const Iter &end() { return last; }
};
int main() {
  R r;
  int sum = 0;
  for (int x : r)
    sum += x;
  return sum == 41 && copied == 2 && r.first.i == 20 ? 42 : 1;
}
