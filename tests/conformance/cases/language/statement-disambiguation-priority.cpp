/* cf-test
purpose = "Keep declaration priority for initialization and a parenthesized array name."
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
  T(a) = 42;
  T(b)(40);
  T(c)[2];
  c[1].n = b.n + 2;
  return a.n == c[1].n ? c[1].n : 0;
}
