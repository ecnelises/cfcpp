/* cf-test
purpose = "A constexpr destructor returns through destruction of its subobjects during constant evaluation."
clauses = ["class.dtor", "expr.const"]
mode = "constexpr"
*/
struct Part {
  int &trace;
  constexpr ~Part() { trace += 2; }
};
struct Whole {
  Part part;
  constexpr ~Whole() {
    part.trace = 40;
    return;
  }
};
constexpr int check() {
  int trace = 0;
  {
    Whole w{{trace}};
  }
  return trace;
}
static_assert(check() == 42);
