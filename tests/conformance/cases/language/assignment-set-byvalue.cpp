/* cf-test
purpose = "Recognize a user-declared by-value copy assignment"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  S &operator=(S other) {
    n = other.n + 1;
    return *this;
  }
};
int main() {
  S a{1}, b{41};
  a = b;
  return a.n;
}
