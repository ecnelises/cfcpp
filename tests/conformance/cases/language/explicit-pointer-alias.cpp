/* cf-test
purpose = "Instantiate a functional cast through an alias of a multiword integer type."
clauses = ["expr.type.conv", "temp.inst"]
mode = "run"
result = 42
*/
using Word = unsigned long long;
template<class U> Word convert(U u) { return Word(u); }
int main() {
  int i = 42;
  return *(int *)convert(&i);
}
