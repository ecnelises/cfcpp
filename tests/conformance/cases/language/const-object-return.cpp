/* cf-test
purpose = "A return first captures the result, then tears down the const automatic object."
clauses = ["stmt.return","class.dtor"]
mode = "run"
result = 42
*/
int result;
struct Item {
  int n;
  ~Item() { result = ++n; }
};
int grab() {
  const Item x{41};
  return x.n;
}
int main() {
  int first = grab();
  return first == 41 ? result : 1;
}
