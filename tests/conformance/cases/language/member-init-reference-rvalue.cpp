/* cf-test
purpose = "An explicit conversion can supply an xvalue to an rvalue reference member"
clauses = ["class.base.init","dcl.init.ref"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
struct Wrap {
  X *p;
  explicit operator X &&() const { return static_cast<X &&>(*p); }
};
struct Ref {
  X &&target;
  Ref(Wrap w) : target(w) {}
};
int main() {
  X a{40};
  Ref r(Wrap{&a});
  r.target.n += 2;
  return a.n;
}
