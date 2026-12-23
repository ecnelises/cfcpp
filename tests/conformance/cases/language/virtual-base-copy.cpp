/* cf-test
purpose = "An implicit copy constructor preserves values and establishes independent subobjects."
clauses = ["class.mi","class.copy.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct L : virtual V {
  int l = 7;
};
struct R : virtual V {
  int r = 9;
};
struct D : L, R {};
int main() {
  D a;
  D b = a;
  a.n = 1;
  return b.n == 42 && b.l == 7 && b.r == 9 && &a.n != &b.n ? 42 : 2;
}
