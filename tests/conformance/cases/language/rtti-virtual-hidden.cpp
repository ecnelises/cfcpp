/* cf-test
purpose = "Two hidden paths to a shared root do not enable a cross-cast but retain the complete object for a cast to void."
clauses = ["expr.dynamic.cast", "class.mi", "class.access.base"]
mode = "run"
result = 42
*/
struct Root {
  int n = 42;
  virtual int f() { return n; }
};
struct First : protected virtual Root {
  Root *view() { return this; }
};
struct Last : protected virtual Root {};
struct Extra {
  virtual int g() { return 0; }
};
struct Join : First, Last, Extra {};
int call(Root *r, Extra *e) {
  if (dynamic_cast<Join *>(r) || dynamic_cast<First *>(r) ||
      dynamic_cast<Extra *>(r))
    return 1;
  if (dynamic_cast<Root *>(e))
    return 2;
  if (dynamic_cast<void *>(r) != dynamic_cast<void *>(e))
    return 3;
  return r->f();
}
int main() {
  Join j;
  return call(j.view(), &j);
}
