/* cf-test
purpose = "Calls through a shared base during construction use the active constructor class."
clauses = ["class.mi","class.cdtor","class.virtual"]
mode = "run"
result = 42
*/
int trace = 0;
struct V {
  virtual int f() { return 1; }
  int invoke() { return f(); }
};
struct L : virtual V {
  int k = 4;
  int f() override { return k; }
  L() { trace = invoke(); }
};
struct R : virtual V {
  int m = 2;
  int f() override { return m; }
  R() { trace = trace * 10 + invoke(); }
};
struct D : L, R {
  int x[6];
  int f() override { return 8; }
};
int main() {
  D d;
  return trace;
}
