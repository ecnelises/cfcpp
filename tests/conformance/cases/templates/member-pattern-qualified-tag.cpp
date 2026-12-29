/* cf-test
purpose = "Resolve an elaborated qualified parameter type in its namespace."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace N {
struct S {
  int n;
};
} // namespace N
template<class T> int f(struct N::S, T);
template<class U> int f(N::S s, U u) { return s.n + u; }
int main() { return f(N::S{40}, 2); }
