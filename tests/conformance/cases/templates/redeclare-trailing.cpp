/* cf-test
purpose = "A trailing requirement can mention renamed function parameters."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T>
int f(T x)
  requires(sizeof(x) > 1);
template <class U>
int f(U y)
  requires(sizeof(y) > 1)
{
  return y;
}
int main() { return f(42); }
