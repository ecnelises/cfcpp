/* cf-test
purpose = "An overloaded shift prevents a parenthesized identifier from declaring an object."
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
  int x = 40;
  T(x) << 2;
  return count;
}
