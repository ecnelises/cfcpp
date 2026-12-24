/* cf-test
purpose = "Constrain a member with the concept supplied to its class."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C> struct A {
  int f()
    requires C<int>
  {
    return 42;
  }
};
int main() { return A<Four>{}.f(); }
