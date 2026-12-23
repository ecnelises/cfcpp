/* cf-test
purpose = "Select dynamically among multiple anonymous union slots and an ordinary field."
clauses = ["class.union.anon","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct S {
  int h;
  union {
    int x;
    int y;
  };
  union {
    int a;
    int b;
  };
};
int read(const S &s, int S::*p) { return s.*p; }
int main() {
  S s{.h = 1, .y = 40, .a = 1};
  return read(s, &S::y) + read(s, &S::a) + read(s, &S::h);
}
