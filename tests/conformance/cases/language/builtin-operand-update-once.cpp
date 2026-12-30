/* cf-test
purpose = "Perform one conversion per update."
clauses = ["over.built"]
mode = "run"
result = 42
*/
struct C {
  int calls = 0, n = 40;
  operator int &() {
    ++calls;
    return n;
  }
};
int main() {
  C c;
  ++c;
  return c.n + c.calls;
}
