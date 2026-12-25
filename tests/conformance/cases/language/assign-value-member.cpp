/* cf-test
purpose = "An implicitly defined assignment invokes a member assignment taking a value parameter and isolates that parameter from the source."
clauses = ["class.copy.assign", "expr.call"]
mode = "run"
result = 42
*/
struct Cell {
  int value;
  constexpr Cell& operator=(Cell other) {
    value = other.value + 1;
    other.value = 99;
    return *this;
  }
};
struct Row { Cell c; };
constexpr int test() {
  Row a{{1}}, b{{41}};
  a = b;
  return b.c.value == 41 ? a.c.value : 2;
}
static_assert(test() == 42);
int main() { return test(); }
