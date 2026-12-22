/* cf-test
purpose = "Using an alias requires access even when its underlying type is public."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  using T = int;
};
X::T x; // cf-fail
