/* cf-test
purpose = "A template-id followed by a name introduces a variable."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
};
template<class T> struct D : B<T> {
  T f() {
    B<T> x{42};
    this->n = x.n;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
