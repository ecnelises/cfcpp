/* cf-test
purpose = "Prefer rvalue binding of a materialized class among viable destinations."
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
*/
struct A {
  A(int, int) {}
};
struct B {
  B(int *) {}
};
int f(A &&) { return 42; }
int f(const A &) { return 0; }
int f(B &&) { return 1; }
int main() { return f({1, 2}); }
