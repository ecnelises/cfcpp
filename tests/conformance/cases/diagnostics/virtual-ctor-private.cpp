/* cf-test
purpose = "Check access to a virtual base default constructor in the most-derived class."
clauses = ["class.mi", "class.base.init", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Root {
private:
  Root() {}

public:
  Root(int) {}
};
struct Arm : virtual Root {
  Arm() : Root(1) {}
};
struct Top : Arm {
  Top() : Arm() {} // cf-fail
};
int main() { Top t; }
