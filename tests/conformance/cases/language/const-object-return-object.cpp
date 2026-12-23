/* cf-test
purpose = "Initialize a const return destination before establishing its restrictions."
clauses = ["stmt.return","class.copy.elision"]
mode = "run"
result = 42
*/
struct X {
  int n;
  ~X() { ++n; }
};
X make() { return X{42}; }
int main() {
  const X x = make();
  return x.n;
}
