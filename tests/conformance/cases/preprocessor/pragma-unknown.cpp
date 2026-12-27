/* cf-test
purpose = "Ignore an unrecognized pragma and remove the operator even inside a larger expression."
clauses = ["cpp.pragma.op", "cpp.pragma"]
mode = "run"
result = 42
*/
int main() {
  return 40 _Pragma("sample (not, a, declaration)") + 2;
}
