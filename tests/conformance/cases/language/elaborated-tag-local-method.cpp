/* cf-test
purpose = "Resolve the enclosing block within a member function."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct X {
  int f() {
    struct A {
      struct S *p;
    };
    struct S {
      int n;
    };
    S s{42};
    A a{&s};
    return a.p->n;
  }
};
int main() { return X{}.f(); }
