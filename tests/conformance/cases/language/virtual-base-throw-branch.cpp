/* cf-test
purpose = "Unwind the first branch and shared root after the next branch throws."
clauses = ["class.mi","except.ctor"]
mode = "run"
result = 42
*/
int n = 0;
struct V {
  V() { ++n; }
  ~V() { n += 40; }
};
struct L : virtual V {
  ~L() { ++n; }
};
struct R : virtual V {
  R() { throw 1; }
};
struct D : L, R {};
int main() {
  try {
    D d;
  } catch (int) {
    return n;
  }
  return 2;
}
