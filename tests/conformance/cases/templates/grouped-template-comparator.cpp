/* cf-test
purpose = "A dependent predicate in a nested noexcept expression sees every parameter."
clauses = ["dcl.meaning", "except.spec"]
mode = "run"
result = 42
*/
struct Less {
  bool operator()(int x, int y) const noexcept { return x < y; }
};
template<class T, class P>
constexpr const T &(max)(T const &a, T const &b,
                         P p) noexcept(noexcept(p(a, b))) {
  return p(a, b) ? b : a;
}
int main() { return (max)(1, 42, Less{}); }
