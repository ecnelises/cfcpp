/* cf-test
purpose = "Preserve commas in a braced default for a complete nested record."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Owner {
  struct Pair;
  int add(Pair p = {19, 23}) { return p.first + p.second; }
  struct Pair {
    int first, second;
  };
};
int main() {
  Owner x;
  return x.add();
}
