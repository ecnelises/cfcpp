/* cf-test
purpose = "Deduce a class type from the object of a conversion operator"
clauses = ["dcl.fct","class.conv.fct","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  template <class T> operator int(this const T & self) { return self.x; }
};
int main() {
  const S s{42};
  return s;
}
