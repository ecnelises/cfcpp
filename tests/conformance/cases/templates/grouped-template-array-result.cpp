/* cf-test
purpose = "Keep the reference and array bound in a function returning a reference to an array."
clauses = ["dcl.meaning", "dcl.array"]
mode = "run"
result = 42
*/
int a[2] = {40, 2};
template<class T> int (&(f)(T n))[2] { return a; }
int main() { return f(1)[0] + f(1)[1]; }
