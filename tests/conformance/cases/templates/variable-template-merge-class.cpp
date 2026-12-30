/* cf-test
purpose = "Renamed class member template parameters match the declaration."
clauses = ["class.static.data", "temp.mem"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class U> U X::v = 42;
int main() { return X::v<int>; }
