/* cf-test
purpose = "The target of a member alias can explicitly name the global type."
clauses = ["basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
using M = int;
struct X {
  int M;
  using K = ::M;
  K v;
};
int main() { return X{1, 42}.v; }
