/* cf-test
purpose = "Complete a member function result type after the class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  struct S *get();
};
struct S {
  int n;
};
S s{42};
S *A::get() { return &s; }
int main() { return A{}.get()->n; }
