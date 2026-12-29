/* cf-test
purpose = "Preserve the dynamic initializer requesting the member."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class A> struct M {
  int f() { return sizeof(A); }
};
int x = M<T>{}.f();
struct T {
  int n = 42;
};
int main() { return x == sizeof(T) ? 42 : 0; }
