/* cf-test
purpose = "Instantiate a member initializer that captures the enclosing specialization."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T n = 40;
  T result = [&](T a) { return n + a; }(2);
};
int main() { return X<int>{}.result; }
