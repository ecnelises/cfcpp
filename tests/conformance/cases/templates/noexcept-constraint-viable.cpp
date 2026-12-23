/* cf-test
purpose = "Retain parameter scope and exception values in a viable constrained overload"
clauses = ["temp.inst","except.spec","temp.constr"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int get() const noexcept { return 42; }
};
struct B {
  int get() const { return 42; }
};
template <class T> struct C {
  int read(T t) noexcept(noexcept(t.get()))
    requires requires { t.get(); }
  {
    return t.get();
  }
};
static_assert(noexcept(C<A>{}.read(A{})));
static_assert(!noexcept(C<B>{}.read(B{})));
int main() { return C<A>{}.read(A{}); }
