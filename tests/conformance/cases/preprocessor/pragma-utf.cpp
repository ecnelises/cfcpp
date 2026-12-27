/* cf-test
purpose = "C++26 removes each Unicode encoding prefix before retokenizing a pragma operand."
clauses = ["cpp.pragma.op", "cpp.pragma"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  _Pragma(u8"setting 1")
  _Pragma(u"setting 2")
  _Pragma(U"setting 3")
  return 42;
}
