/* cf-test
purpose = "Introduce assignment from a type parameter alongside a member overload."
clauses = ["temp.inst", "namespace.udecl"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
template<class T> struct C : T {
  using T::operator=;
  C &operator=(int x) {
    this->n = x;
    return *this;
  }
};
int main() {
  C<Base> c;
  c = 2;
  int x = c.n;
  c = Base{40};
  return x + c.n;
}
