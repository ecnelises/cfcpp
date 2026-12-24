/* cf-test
purpose = "Use an explicit object parameter in a precondition and a postcondition."
clauses = ["dcl.contract.func", "dcl.fct"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int n;
  int read(this X &self) pre(self.n > 0) post(r : r == self.n) {
    return self.n;
  }
};
int main() {
  X x{42};
  return x.read();
}
