/* cf-test
purpose = "Destroy the temporary bound to a default reference argument before copying the next element."
clauses = ["class.temporary", "class.copy.ctor"]
mode = "run"
result = 42
*/
int trace = 0;
struct Token {
  Token() { trace = 10 * trace + 1; }
  ~Token() { trace = 10 * trace + 3; }
};
struct Cell {
  Cell() {}
  Cell(const Cell&, const Token& = Token{}) { trace = 10 * trace + 2; }
};
struct Row { Cell slots[2]; };
int main() {
  Row a{};
  Row b = a;
  return trace == 123123 ? 42 : 1;
}
