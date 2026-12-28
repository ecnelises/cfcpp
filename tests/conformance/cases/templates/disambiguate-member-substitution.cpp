/* cf-test
purpose = "Discard the candidate when a member template-id cannot form the trailing return type."
clauses = ["temp.names", "expr.ref", "temp.deduct"]
mode = "run"
result = 42
*/
struct Good {
  template<class U> int get() { return 40; }
};
struct Bad {
  int get() { return 0; }
};
template<class T> auto read(T x) -> decltype(x.template get<int>()) {
  return x.template get<int>();
}
int read(...) { return 2; }
int main() { return read(Good{}) + read(Bad{}); }
