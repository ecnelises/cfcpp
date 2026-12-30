/* cf-test
purpose = "Evaluate the conversion only once."
clauses = ["over.built"]
mode = "run"
result = 42
*/
int calls;
struct C {
  operator int() {
    ++calls;
    return ~41;
  }
};
int main() {
  auto x = ~C{};
  return x + calls;
}
