/* cf-test
purpose = "Reconstruct a pointer using dependent source and target types."
clauses = ["expr.type.conv", "expr.reinterpret.cast", "temp.inst"]
mode = "run"
result = 42
*/
template<class T, class U> T convert(U u) { return T(u); }
int main() {
  int i = 42;
  return *convert<int *>(convert<unsigned long long>(&i));
}
