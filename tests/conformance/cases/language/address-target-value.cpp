/* cf-test
purpose = "Deduce a constant argument inside the result type of a class template."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <int I> struct Number {
  int get() { return I; }
};
template <int I> Number<I> f() { return {}; }
int main() {
  Number<42> (*p)() = f;
  return p().get();
}
