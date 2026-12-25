/* cf-test
purpose = "A pointer to a const lvalue-qualified member may drop noexcept."
clauses = ["over.over", "temp.deduct.funcaddr", "conv.fctptr"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(T n) const & noexcept { return n + 2; }
};
int main() {
  int (Box::*p)(int) const & = &Box::get;
  const Box b{};
  return (b.*p)(40);
}
