/* cf-test
purpose = "Select a member of a conditional xvalue that names two different subobjects."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int x;
};
struct A {
  D p, q;
  ~A() { --live; }
  A(int v) : p{v}, q{v + 1} { ++live; }
};
bool on() { return true; }
const int &r = (on() ? A(42).p : A(2).q).x;
int main() {
  if (live != 1)
    return 4;
  return r;
}
