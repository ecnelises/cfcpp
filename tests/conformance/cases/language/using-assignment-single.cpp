/* cf-test
purpose = "Copy the only base of an otherwise empty derived class."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct Item {
  int n;
};
struct D : Item {
  using Item::operator=;
};
int main() {
  D d;
  d = Item{42};
  return d.n;
}
