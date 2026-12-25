/* cf-test
purpose = "Retain attributes on both a member list and an individual declarator"
clauses = ["dcl.attr.nouniqueaddr", "class.mem"]
mode = "run"
result = 42
*/
template <class T> struct Data {
  [[no_unique_address]] T a, b;
  T c [[no_unique_address]], d;
};
int main() {
  Data<int> data{10, 11, 12, 9};
  return data.a + data.b + data.c + data.d;
}
