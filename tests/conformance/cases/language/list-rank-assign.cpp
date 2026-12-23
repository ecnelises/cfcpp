/* cf-test
purpose = "Empty lists can select the implicit move assignment of an aggregate"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  explicit X(int) {}
};
struct Y {
  int value;
  Y &operator=(X) {
    value = 0;
    return *this;
  }
};
int main() {
  Y y{1};
  y = {};
  return y.value + 42;
}
