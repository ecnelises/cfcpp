/* cf-test
purpose = "Destringize a wide literal and ignore an unknown pragma after retokenizing quotes and backslashes."
clauses = ["cpp.pragma.op", "cpp.pragma"]
mode = "run"
result = 42
*/
int main() {
  return 40 + _Pragma(L"listing on \"..\\listing.dir\"") 2;
}
