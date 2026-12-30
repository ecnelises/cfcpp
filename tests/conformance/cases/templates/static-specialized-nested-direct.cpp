/* cf-test
purpose = "Specialize a member of a delayed nested class through the primary template-id."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    static int n;
  };
};
template<> int O<int>::R::n = 42;
int main() { return O<int>::R::n; }
