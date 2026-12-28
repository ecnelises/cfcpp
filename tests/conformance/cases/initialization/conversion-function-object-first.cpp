/* cf-test
purpose = "A better implicit object sequence wins before comparing conversions of the return values."
clauses = ["over.ics.rank", "over.match.best", "over.match.conv"]
mode = "run"
result = 42
*/
struct A { int n; };
struct B : A {};
struct C : B {};
struct X {
  B b{{1}};
  C c{{{42}}};
  operator B *() const { return nullptr; }
  operator C *() { return &c; }
};
int main() {
  X x;
  A *p = x;
  return p->n;
}
