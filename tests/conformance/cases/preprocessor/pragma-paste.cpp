/* cf-test
purpose = "Recognize the pragma operator after pasting an identifier and rescanning its replacement."
clauses = ["cpp.pragma.op", "cpp.concat", "cpp.rescan"]
mode = "run"
result = 42
*/
#define JOIN(a,b) a##b
int main() {
  JOIN(_Pra,gma)("not_recognized 1")
  return 42;
}
