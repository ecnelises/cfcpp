/* cf-test
purpose = "Check an intermediate private type before resolving the terminal static member."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class O {
  struct P {
    static constexpr int k = 42;
  };
};
int main() { return O::P::k; } // cf-fail
