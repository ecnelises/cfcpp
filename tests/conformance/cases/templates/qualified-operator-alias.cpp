/* cf-test
purpose = "A base alias remains usable as the qualifier."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  B &operator=(T value) {
    n = value;
    return *this;
  }
};
template<class T> struct D : B<T> {
  T f() {
    using A = B<T>;
    A::operator=(42);
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
