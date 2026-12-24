/* cf-test
purpose = "Remove the candidate when a member expression or its invocation cannot be formed."
clauses = ["temp.deduct", "over.match"]
mode = "run"
result = 42
*/
struct X {
  int value() { return 12; }
};
struct Y {
  int value;
};
struct Z {};
template <class T> auto get(T x) -> decltype(x.value()) { return x.value(); }
int get(...) { return 10; }
int main() { return get(X{}) + get(Y{}) + get(Z{}) + get(0); }
