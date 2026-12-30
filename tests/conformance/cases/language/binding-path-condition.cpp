/* cf-test
purpose = "Destroy the contextual conversion object at full-expression end while retaining the owner."
clauses = ["stmt.dcl"]
mode = "run"
result = 42
*/
int live, count;
struct D {
  int x, y;
  D(int v) : x(v), y(v + 1) { ++live; }
  ~D() { --live; }
};
struct Cond {
  operator bool() {
    ++count;
    return true;
  }
  ~Cond() { count += 10; }
};
int main() {
  static auto &&v = Cond{} ? D(42).x : D(5).y;
  if (count != 11 || live != 1)
    return 2;
  return v;
}
