/* cf-test
purpose = "Complete a previously named class after renaming its type and integer parameters, with a two-dimensional field."
clauses = ["temp.inst", "temp.res", "dcl.array"]
mode = "run"
result = 42
*/
template<class T, int N> struct Sheet;
Sheet<int, 2> *pending;
template<class Value, int Rows> struct Sheet {
  Value cells[Rows][Rows + 1];
};
static_assert(sizeof(*pending) == sizeof(int) * 6);
int main() {
  Sheet<int, 2> sheet{};
  pending = &sheet;
  pending->cells[1][2] = 42;
  return sheet.cells[1][2];
}
