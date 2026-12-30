/* cf-test
purpose = "Reject an inaccessible dependent qualifier after substitution."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> int f() { return T::P::k; } // cf-fail
class A {
  struct P {
    static constexpr int k = 42;
  };
};
int main() { return f<A>(); }
