/* cf-test
purpose = "Use an explicit this expression in a class template initializer."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T n = 42;
  int result = [&] { return this->n; }();
};
int main() {
  X<int> x;
  return x.result;
}
