/* cf-test
purpose = "Order conversion function templates with corresponding target types."
clauses = ["temp.func.order", "temp.constr.order", "temp.deduct.conv"]
mode = "run"
result = 42
*/
template <class T>
concept Big = sizeof(T) >= 4;
struct Source {
  template <class T> operator T() const { return 0; }
  template <Big U> operator U() const { return 42; }
};
int main() {
  int n = Source{};
  return n;
}
