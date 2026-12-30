/* cf-test
purpose = "A better hidden friend conjunction still wins."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct X {
  explicit operator bool() const { return false; }
  friend int operator&&(X, X) { return 42; }
};
int main() { return X{} && X{}; }
