/* cf-test
purpose = "A conversion function can supply an aggregate lvalue to a reference member"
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
  X &target;
  Ref(Wrap w) : target(w) {}
};
int main() {
  X a{42};
  Ref r(Wrap{&a});
  return r.target.n;
}
