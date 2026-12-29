/* cf-test
purpose = "Keep a local tag independent of the member function owner."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct X {
  int f() {
    struct S *p = nullptr;
    struct S {
      int n;
    };
    S s{42};
    p = &s;
    return p->n;
  }
};
int main() { return X{}.f(); }
