/* cf-test
purpose = "Require a class granting friendship."
clauses = ["class.friend", "class.mem.general"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
friend int f(); // cf-fail
