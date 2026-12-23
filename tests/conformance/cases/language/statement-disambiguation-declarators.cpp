/* cf-test
purpose = "Keep declaration priority for a complete list of init-declarators."
clauses = ["stmt.ambig","expr.type.conv","dcl.meaning"]
mode = "run"
result = 42
*/
int count;
struct T {
  int n;
  T(int n = 0) : n(n) { count = n; }
  void operator<<(int v) { count = n + v; }
  void operator+(int v) { count = n + v; }
  void operator++(int) { count = n + 1; }
  void operator+=(int v) { count = n + v; }
  int &operator[](int) {
    count = n;
    return count;
  }
  T operator()(int v) { return T(n + v); }
};
int main() {
  T(a), b, c = 42;
  a.n = c.n;
  return a.n + b.n;
}
