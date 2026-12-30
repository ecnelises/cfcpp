/* cf-test
purpose = "Evaluate the chosen subscript exactly once and keep the complete array owner alive."
clauses = ["stmt.dcl", "class.temporary"]
mode = "run"
result = 42
*/
int live, indices;
struct A {
  int x[2];
  A(int v) : x{v, v + 1} { ++live; }
  ~A() { --live; }
};
int get() {
  ++indices;
  return 1;
}
bool yes() { return true; }
int main() {
  static const int &r = yes() ? A(41).x[get()] : A(5).x[0];
  if (indices != 1 || live != 1)
    return 1;
  return r;
}
