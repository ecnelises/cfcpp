/* cf-test
purpose = "A parenthesized reference member initializer can use an explicit conversion to the referent"
clauses = ["class.base.init","dcl.init.ref"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
struct Wrap {
  X &x;
  explicit operator X &() const { return x; }
};
struct Ref {
  X &v;
  Ref(Wrap a) : v(a) {}
};
int main() {
  X x{40};
  Ref r(Wrap{x});
  r.v.n += 2;
  return x.n;
}
