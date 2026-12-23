/* cf-test
purpose = "Disambiguate an expression beginning like a pointer declarator."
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
  int *p = &x;
  T(*p) + 2;
  return count;
}
