/* cf-test
purpose = "A trailing return type after member qualifiers participates in target deduction."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Box {
  template<class R> auto get() const & noexcept(true) -> R { return 42; }
};
int main() {
  int (Box::*p)() const & noexcept = &Box::get;
  Box b;
  return (b.*p)();
}
