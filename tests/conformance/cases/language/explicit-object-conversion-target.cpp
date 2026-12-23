/* cf-test
purpose = "Deduce independent template arguments from the object and destination"
clauses = ["dcl.fct","class.conv.fct","temp.deduct.conv"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  template <class U, class T> operator U(this const T & self) {
    return U(self.x);
  }
};
int main() {
  long v = S{42};
  return v;
}
