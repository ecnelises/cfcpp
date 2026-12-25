/* cf-test
purpose = "Support partial this and explicit-object base subobject calls and identity checks in C++23/26 constant evaluation."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct B {
  int x;
  constexpr int m() const { return 42; }
};
struct D : B {
  int y;
  int check_implicit() {
    static_assert(this->B::m() == 42);
    static_assert(&this->x == &static_cast<B *>(this)->x);
    return B::m();
  }
  int check_explicit(this D &self) {
    static_assert(self.B::m() == 42);
    static_assert(&self.x == &static_cast<B &>(self).x);
    return self.B::m();
  }
};
int main() {
  D d{{1}, 2};
  return d.check_implicit() == 42 && d.check_explicit() == 42 ? 42 : 1;
}
