/* cf-test
purpose = "Complete two previously used specializations before a later call reuses one of them."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T, class U> int sum(T, U);
int f() { return sum(1, 2) + sum(4, 5L); }
template <class X, class Y> int sum(X x, Y y) { return x + y; }
int main() { return f() + sum(10, 20); }
