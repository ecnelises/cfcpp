/* cf-test
purpose = "A conversion function template does not supply a concrete call signature."
clauses = ["over.call.object", "temp.deduct.conv"]
mode = "diagnose"
code = "E.lookup.member"
*/
template<class T> using Fn = T (*)(T);
struct Task { template<class T> operator Fn<T>() const; };
int main() {
  return Task{}(40); // cf-fail
}
