/* cf-test
purpose = "A true conditional explicit guide cannot be selected by copy-list-initialization."
clauses = ["dcl.fct.spec", "expr.const", "over.match.class.deduct"]
mode = "diagnose"
code = "E.init.explicit"
*/
template<class T> struct X {
  int i;
};
template<class T> explicit(sizeof(T) == 4) X(T) -> X<int>;
int main() {
  X x = {42}; // cf-fail
  return x.i;
}
