/* cf-test
purpose = "Dispatch an override with an ellipsis and no named argument."
clauses = ["class.virtual", "expr.call"]
mode = "run"
result = 42
*/
struct Left {
  virtual int f(...) const = 0;
  int n = 20;
};
struct Right {
  virtual int f(...) const = 0;
  int m = 22;
};
struct Join : Left, Right {
  int f(...) const override { return n + m; }
};
int call(const Right &r) { return r.f(); }
int main() {
  Join j;
  return call(j);
}
