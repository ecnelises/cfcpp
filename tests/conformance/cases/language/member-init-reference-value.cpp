/* cf-test
purpose = "Binding a const reference member preserves the converted referent"
clauses = ["class.base.init","dcl.init.ref"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
struct Wrap {
  X *p;
  operator X &() const { return *p; }
};
struct Ref {
  const X &target;
  Ref(Wrap w) : target(w) {}
};
int main() {
  X a{0};
  Ref r(Wrap{&a});
  a.n = 42;
  return r.target.n;
}
