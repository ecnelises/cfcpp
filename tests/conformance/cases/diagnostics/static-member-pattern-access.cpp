/* cf-test
purpose = "Do not expose the private primary through its specialization."
clauses = ["temp.spec", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  template<class T> static constexpr int n = 1;
};
template<class T> constexpr int A::n<T *> = 42;
int main() { return A::n<int *>; } // cf-fail
