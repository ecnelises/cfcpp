/* cf-test
purpose = "A defaulted copy assignment calls the operator taking a value parameter for each element of a member array."
clauses = ["class.copy.assign"]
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
struct Row {
  Cell c[2];
  Row& operator=(const Row&) = default;
};
int main() {
  Row a{}, b{{{17}, {23}}};
  a = b;
  return a.c[0].value + a.c[1].value;
}
