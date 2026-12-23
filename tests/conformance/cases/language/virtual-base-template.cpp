/* cf-test
purpose = "A template-id can name an indirect virtual base initializer."
clauses = ["class.mi","temp.inst","class.base.init"]
mode = "run"
result = 42
*/
template <class T> struct Root {
  T n;
  Root(T x) : n(x) {}
};
template <class T> struct Child : virtual Root<T> {
  Child() : Root<T>(1) {}
};
struct D : Child<int> {
  D() : Root<int>(42) {}
};
int main() {
  D d;
  return d.n;
}
