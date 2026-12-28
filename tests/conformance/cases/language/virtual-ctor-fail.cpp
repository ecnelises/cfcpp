/* cf-test
purpose = "Unwind only initialized subobjects before entering a constructor function-try-block."
clauses = ["class.mi", "class.base.init", "except.ctor"]
mode = "run"
result = 42
*/
int log;
struct Root {
  int v;
  Root(int n) : v(n) { log += n; }
  ~Root() { log += 1; }
};
struct Arm : virtual Root {
  Arm(int n) try : Root(n) { throw v; } catch (int i) {
    log += i;
    throw;
  }
};
struct Top : Arm {
  int pad[3];
  Top() : Root(12), Arm(3) {}
};
int main() {
  try {
    Arm a(8);
  } catch (int v) {
    if (log != 17 || v != 8)
      return 1;
  }
  try {
    Top t;
  } catch (int v) {
    if (v != 12)
      return 2;
  }
  return log;
}
