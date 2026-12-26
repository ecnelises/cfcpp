/* cf-test
purpose = "Each expansion-statement instance may introduce its own structured binding pack."
clauses = ["dcl.pre", "dcl.struct.bind", "temp.pre", "stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
struct Pair { int a, b; };
struct Single { int n; };
int main() {
  int n = 0;
  template for (auto value : {Pair{9, 12}, Single{21}}) {
    auto [...parts] = value;
    n += (0 + ... + parts);
  }
  return n;
}
