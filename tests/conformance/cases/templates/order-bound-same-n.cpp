/* cf-test
purpose = "Compare the repeated bound in a template-id and an array reference."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template <class T, int N> struct Arr {};
template <class T, int N> int sum(Arr<T, N> a, T (&)[N]) { return N; }
int main() {
  int arr[42];
  return sum(Arr<int, 42>{}, arr);
}
