/* cf-test
purpose = "An elaborated template-id cannot name an alias template."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  T n;
};
template<class T> using Y = X<T>;
struct Y<int> *p; // cf-fail
int main() { return 42; }
