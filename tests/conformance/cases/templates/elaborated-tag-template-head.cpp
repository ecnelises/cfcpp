/* cf-test
purpose = "Discover a non-dependent tag in a nested class template."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> struct Y {
    struct A *p;
  };
};
A *a;
int main() { return a ? 0 : 42; }
