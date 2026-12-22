/* cf-test
purpose = "Copy-initialization cannot use the only available explicit move constructor"
clauses = ["dcl.init","over.match.ctor"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct X {
  X();
  explicit X(X &&);
};
int main() {
  X a;
  X b = static_cast<X &&>(a); // cf-fail
}
