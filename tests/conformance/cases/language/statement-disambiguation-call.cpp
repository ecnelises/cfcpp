/* cf-test
purpose = "A call expression followed by a shift cannot declare a function."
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
  int x = 38;
  T(x)(2) << 2;
  return count;
}
