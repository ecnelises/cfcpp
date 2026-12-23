/* cf-test
purpose = "An exception in the most-derived body unwinds the common base only once."
clauses = ["class.mi","except.ctor"]
mode = "run"
result = 42
*/
int trace = 0;
struct V {
  int n = 1;
  V() { trace += 1; }
  ~V() { trace += 40; }
};
struct L : virtual V {
  ~L() { trace += 1; }
};
struct R : virtual V {};
struct D : L, R {
  D() { throw 2; }
};
int main() {
  try {
    D x;
  } catch (int) {
    return trace;
  }
  return 0;
}
