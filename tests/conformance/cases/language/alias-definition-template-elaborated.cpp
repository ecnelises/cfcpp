/* cf-test
purpose = "Refer to an existing class through a dependent elaborated type."
clauses = ["dcl.typedef", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T x;
};
template<class T> using A = struct B<T>;
int main() {
  A<int> a{42};
  return a.x;
}
