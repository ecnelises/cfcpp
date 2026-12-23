/* cf-test
purpose = "Rank an rvalue reference against a const lvalue qualified receiver."
clauses = ["over.match.oper","over.ics.rank"]
mode = "run"
result = 42
*/
struct X {
  int operator+(int) const & { return 1; }
};
int operator+(X &&, int) { return 42; }
int main() { return X{} + 1; }
