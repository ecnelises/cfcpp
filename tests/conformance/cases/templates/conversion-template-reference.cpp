/* cf-test
purpose = "Bind a mutable reference through a conversion template returning a reference"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int x;
  template <class U> operator U &() { return x; }
};
int main() {
  X x{41};
  int &i = x;
  ++i;
  return x.x;
}
