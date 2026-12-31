/* cf-test
purpose = "Require access to the written scalar alias when forming a type in a class template."
clauses = ["class.access", "temp.res"]
mode = "diagnose"
code = "E.member.access"
*/
class Secret { using Key = int; };
template<class T> struct Box {
  using Value = Secret::Key; // cf-fail
  Value data;
};
int main() { return Box<int>{42}.data; }
