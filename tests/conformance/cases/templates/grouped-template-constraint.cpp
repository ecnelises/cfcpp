/* cf-test
purpose = "Check the trailing requirement in the declared parameter scope."
clauses = ["dcl.meaning", "temp.constr"]
mode = "run"
result = 42
*/
template<class T>
int(f)(T a)
  requires(sizeof(T) > 1)
{
  return a;
}
int main() { return f(42); }
