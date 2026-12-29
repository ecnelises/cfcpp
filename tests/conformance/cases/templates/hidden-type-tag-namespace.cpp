/* cf-test
purpose = "The class key reaches a class in an enclosing namespace behind a variable."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
struct M {
  int a;
};
namespace X {
int M;
struct M y{42};
} // namespace X
int main() { return X::y.a; }
