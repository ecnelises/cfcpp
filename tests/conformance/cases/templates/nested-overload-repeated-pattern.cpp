/* cf-test
purpose = "Strip matched reference constructors before comparing repeated parameters."
clauses = ["temp.deduct.partial","temp.func.order"]
mode = "run"
result = 42
hosted = false
*/
template <class T, class U> struct W {};
template <class T, class U> int f(W<T, U>) { return 1; }
template <class T> int f(W<T &, T>) { return 42; }
int main() { return f(W<int &, int>{}); }
