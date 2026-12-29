/* cf-test
purpose = "Only the class in the member return type escapes the function."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S *f() {
    struct R *r;
    return nullptr;
  }
};
S *p;
int main() { return X<int>{}.f() == p ? 42 : 1; }
