/* cf-test
purpose = "Resolve address equality of overlapping [[no_unique_address]] and empty base subobjects on unknown references in constant evaluation."
clauses = ["expr.const", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
years = [23,26]
*/
struct Empty {};
struct Pair {
  [[no_unique_address]] Empty e;
  int x;
};
struct Derived : Empty {
  int x;
};
struct TwoEmpty {
  [[no_unique_address]] Empty a;
  [[no_unique_address]] Empty b;
};
constexpr bool same_member(const Pair &p) {
  return static_cast<const void *>(&p.e) == static_cast<const void *>(&p.x);
}
constexpr bool same_base(const Derived &d) {
  return static_cast<const void *>(static_cast<const Empty *>(&d)) ==
         static_cast<const void *>(&d.x);
}
constexpr bool diff_empty(const TwoEmpty &t) { return &t.a != &t.b; }
constexpr bool same_args(const Empty &e, const int &x) {
  return static_cast<const void *>(&e) == static_cast<const void *>(&x);
}
void check(const Pair &p, const Derived &d, const TwoEmpty &t) {
  static_assert(same_member(p));
  static_assert(same_base(d));
  static_assert(diff_empty(t));
  static_assert(same_args(p.e, p.x));
}
int main() {
  Pair p{{}, 42};
  Derived d{{}, 42};
  TwoEmpty t{};
  check(p, d, t);
  return same_member(p) && same_base(d) && diff_empty(t) && same_args(p.e, p.x)
             ? 42
             : 1;
}
