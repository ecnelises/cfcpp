/* cf-test
purpose = "Define a const member through a nested template-id qualifier."
clauses = ["temp.expl.spec", "class.static.data"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    static const int n;
  };
};
template<> const int O<int>::R::n = 42;
int main() { return O<int>::R::n; }
