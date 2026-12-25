/* cf-test
purpose = "The viability of a one-argument call does not depend on a two-argument template constraint."
clauses = ["over.match.viable", "temp.deduct", "temp.constr.constr"]
mode = "run"
result = 42
*/
template<class T> concept Good = requires(T a) { a.f(a); };
struct X {
  int f(X) { return 42; }
  template<class T> requires Good<T> int f(T, int);
};
static_assert(Good<X>);
int main() { return X{}.f(X{}); }
