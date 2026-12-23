/* cf-test
purpose = "Expand a constructor using-declaration across multiple and empty base packs."
clauses = ["class.inhctor.init", "temp.variadic", "namespace.udecl"]
mode = "run"
result = 42
*/
struct Left {
  int a = 20;
  Left() = default;
  Left(int x) : a(x) {}
};
struct Right {
  int b = 12;
  Right() = default;
  Right(double x) : b(int(x)) {}
};
template <class... T> struct Child : T... {
  using T::T...;
};
int main() {
  Child<> empty;
  Child<Left, Right> d(30);
  Child<Left, Right> r(22.0);
  return r.a + r.b == 42 ? d.a + d.b : 1;
}
