/* cf-test
purpose = "A public alias can designate a private nested type."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class O {
  struct P {
    static constexpr int k = 42;
  };

public:
  using A = P;
};
int main() { return O::A::k; }
