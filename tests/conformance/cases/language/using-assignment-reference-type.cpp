/* cf-test
purpose = "Verify the exact reference type of a qualified call using a variable template."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
template<class> constexpr bool valid = false;
struct B;
template<> constexpr bool valid<B &> = true;
struct B {
  int n;
};
struct D : B {
  using B::operator=;
  int x;
};
int main() {
  D d{{0}, 22}, e{{20}, 99};
  auto &r = d.B::operator=(e);
  static_assert(valid<decltype(r)>);
  return d.n + d.x;
}
