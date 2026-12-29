/* cf-test
purpose = "Use a nested class completed later in a complete-class context."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
  struct S f() { return {42}; }
  struct S {
    int n;
  };
};
int main() { return X<int>{}.f().n; }
