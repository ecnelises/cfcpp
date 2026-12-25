/* cf-test
purpose = "The implicit assignment of a derived class evaluates the base assignment using a separate value parameter."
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
struct Child : Cell { int tail; };
int main() {
  Child a{}, b{{40}, 1};
  a = b;
  return a.value + a.tail;
}
