/* cf-test
purpose = "Reject a noncopyable iterator returned by lvalue reference."
clauses = ["stmt.ranged", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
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
  Iter &begin() { return first; }
  Iter &end() { return last; }
};
int main() {
  R r;
  int sum = 0;
  for (int x : r) // cf-fail
    sum += x;
  return sum == 41 && copied == 0 && r.first.i == 20 ? 42 : 1;
}
