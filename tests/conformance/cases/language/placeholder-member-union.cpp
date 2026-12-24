/* cf-test
purpose = "Allow repeated non-static members of a named union."
clauses = ["basic.scope.scope", "class.union"]
mode = "run"
result = 42
years = [26]
*/
union U {
  int _;
  long _;
};
int main() {
  U u{42};
  return sizeof(u) == sizeof(long) ? 42 : 1;
}
