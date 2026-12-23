/* cf-test
purpose = "All dimensions are inferred even if the array element comes from a dependent type."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T, unsigned X, unsigned Y>
int area(typename T::value (&grid)[X][Y]) {
  return X * Y;
}
struct A {
  using value = int;
};
int main() {
  int a[6][7];
  return area<A>(a);
}
