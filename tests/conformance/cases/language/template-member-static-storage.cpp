/* cf-test
purpose = "Retain separate mutable objects for distinct class specializations."
clauses = ["temp.static","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static T n;
};
template <class U> U X<U>::n = 40;
int main() {
  X<int>::n += 2;
  return X<char>::n + X<int>::n - 40;
}
